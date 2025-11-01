#include "websocket.h"
#include "client.h"
#include "database.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <pthread.h>

static pthread_rwlock_t history_lock = PTHREAD_RWLOCK_INITIALIZER;

static void send_to_client(struct client *c, const char *msg) {
    if (!c || !c->wsi || !msg) return;
    size_t msg_len = strlen(msg);
    unsigned char *buf = malloc(LWS_PRE + msg_len);
    if (!buf) return;
    memcpy(buf + LWS_PRE, msg, msg_len);
    lws_write(c->wsi, buf + LWS_PRE, msg_len, LWS_WRITE_TEXT);
    free(buf);
}

void broadcast_text(const char *message) {
    if (!message) return;
    size_t msg_len = strlen(message);
    unsigned char *buf = malloc(LWS_PRE + msg_len);
    if (!buf) return;
    memcpy(buf + LWS_PRE, message, msg_len);
    int count = 0;
    struct lws **wsis = collect_wsis(&count);
    for (int i = 0; i < count; i++) {
        struct lws *wsi = wsis[i];
        if (wsi) {
            lws_write(wsi, buf + LWS_PRE, msg_len, LWS_WRITE_TEXT);
        }
    }
    free(wsis);
    free(buf);
}

static void broadcast_counts() {
    int readers=0, writers=0;
    count_roles(&readers, &writers);
    char buf[128];
    snprintf(buf, sizeof(buf), "SYSTEM_COUNTS:%d:%d", readers, writers);
    broadcast_text(buf);
}

static int active_readers() {
    int r=0,w=0;
    count_roles(&r, &w);
    return r;
}

static int active_writers() {
    int r=0,w=0;
    count_roles(&r, &w);
    return w;
}

static int can_admit_as_reader() {
    return active_writers() == 0;
}

static int can_admit_as_writer() {
    return active_writers() == 0 && active_readers() == 0;
}

int ws_callback(struct lws *wsi, enum lws_callback_reasons reason,
                       void *user, void *in, size_t len) {
    (void)user;
    switch (reason) {
        case LWS_CALLBACK_ESTABLISHED: {
            add_client(wsi);
            break;
        }
        case LWS_CALLBACK_RECEIVE: {
            char *msg = malloc(len + 1);
            if (!msg) break;
            memcpy(msg, in, len);
            msg[len] = '\0';
            struct client *c = find_client(wsi);
            if (!c) { free(msg); break; }

            if (strncmp(msg, "username:", 9) == 0) {
                char *uname = msg + 9;
                while (*uname == ' ' || *uname == '\t') uname++;
                snprintf(c->username, MAX_NAME_LEN, "%s", uname);
            } else if (strncmp(msg, "role:", 5) == 0) {
                char *r = msg + 5;
                while (*r == ' ' || *r == '\t') r++;
                if (strcasecmp(r, "WRITER") == 0) {
                    if (can_admit_as_writer()) {
                        snprintf(c->role, MAX_ROLE_LEN, "WRITER");
                        pthread_rwlock_rdlock(&history_lock);
                        char *snap = db_get_history_snapshot(HISTORY_LIMIT);
                        pthread_rwlock_unlock(&history_lock);
                        if (snap) {
                            send_to_client(c, snap);
                            free(snap);
                        }
                        send_to_client(c, "ROLE_CONFIRMED:writer");
                        char sysmsg[200];
                        snprintf(sysmsg, sizeof(sysmsg), "System: %s joined as Writer", c->username);
                        broadcast_text(sysmsg);
                    } else {
                        send_to_client(c, "ROLE_DENIED:A writer or readers are already inside.");
                    }
                } else {
                    if (can_admit_as_reader()) {
                        snprintf(c->role, MAX_ROLE_LEN, "READER");
                        pthread_rwlock_rdlock(&history_lock);
                        char *snap = db_get_history_snapshot(HISTORY_LIMIT);
                        pthread_rwlock_unlock(&history_lock);
                        if (snap) {
                            send_to_client(c, snap);
                            free(snap);
                        }
                        send_to_client(c, "ROLE_CONFIRMED:reader");
                        char sysmsg[200];
                        snprintf(sysmsg, sizeof(sysmsg), "System: %s joined as Reader", c->username);
                        broadcast_text(sysmsg);
                    } else {
                        send_to_client(c, "ROLE_DENIED:A writer is already inside.");
                    }
                }
                broadcast_counts();
            } else if (strncmp(msg, "get_history", 11) == 0) {
                pthread_rwlock_rdlock(&history_lock);
                char *snap = db_get_history_snapshot(HISTORY_LIMIT);
                pthread_rwlock_unlock(&history_lock);
                if (snap) {
                    send_to_client(c, snap);
                    free(snap);
                } else {
                    send_to_client(c, "");
                }
            } else {
                if (strcasecmp(c->role, "WRITER") != 0) {
                    char err[200];
                    snprintf(err, sizeof(err), "System: You are a READER — you cannot send messages.");
                    send_to_client(c, err);
                } else {
                    char out[MAX_MSG_LEN];
                    time_t now = time(NULL);
                    struct tm *tm_info = localtime(&now);
                    char timestr[32];
                    strftime(timestr, sizeof(timestr), "%Y-%m-%d %H:%M:%S", tm_info);

                    snprintf(out, sizeof(out), "%s: %s (%s)", c->username[0] ? c->username : "Anon", msg, timestr);

                    pthread_rwlock_wrlock(&history_lock);
                    if (db_insert_message(c->username, msg) != 0) {
                        fprintf(stderr, "Warning: failed to insert message into DB\n");
                    }
                    pthread_rwlock_unlock(&history_lock);

                    broadcast_text(out);
                }
            }
            free(msg);
            break;
        }
        case LWS_CALLBACK_CLOSED: {
            struct client *c = find_client(wsi);
            if (c && strcasecmp(c->role, "WRITER") == 0) {
                char sysmsg[200];
                snprintf(sysmsg, sizeof(sysmsg), "System: %s disconnected.", c->username);
                remove_client(wsi);
                broadcast_text(sysmsg);
                broadcast_counts();
            } else {
                remove_client(wsi);
                broadcast_counts();
            }
            break;
        }
        default: break;
    }
    return 0;
}
