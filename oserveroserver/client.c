#include "client.h"
#include <pthread.h>
#include <stdlib.h>
#include <string.h>

static struct client *clients_head = NULL;
static pthread_mutex_t clients_mutex = PTHREAD_MUTEX_INITIALIZER;

void add_client(struct lws *wsi) {
    struct client *c = calloc(1, sizeof(struct client));
    if (!c) return;
    c->wsi = wsi;
    snprintf(c->username, MAX_NAME_LEN, "Anonymous");
    snprintf(c->role, MAX_ROLE_LEN, "NONE"); // No role until set
    pthread_mutex_lock(&clients_mutex);
    c->next = clients_head;
    clients_head = c;
    pthread_mutex_unlock(&clients_mutex);
}

void remove_client(struct lws *wsi) {
    pthread_mutex_lock(&clients_mutex);
    struct client **p = &clients_head;
    while (*p) {
        if ((*p)->wsi == wsi) {
            struct client *tofree = *p;
            *p = tofree->next;
            free(tofree);
            break;
        }
        p = &(*p)->next;
    }
    pthread_mutex_unlock(&clients_mutex);
}

struct client* find_client(struct lws *wsi) {
    struct client *found = NULL;
    pthread_mutex_lock(&clients_mutex);
    struct client *p = clients_head;
    while (p) {
        if (p->wsi == wsi) {
            found = p;
            break;
        }
        p = p->next;
    }
    pthread_mutex_unlock(&clients_mutex);
    return found;
}

void count_roles(int *readers, int *writers) {
    int r=0, w=0;
    pthread_mutex_lock(&clients_mutex);
    struct client *p = clients_head;
    while (p) {
        if (strcasecmp(p->role, "WRITER") == 0) w++;
        else if (strcasecmp(p->role, "READER") == 0) r++;
        p = p->next;
    }
    pthread_mutex_unlock(&clients_mutex);
    if (readers) *readers = r;
    if (writers) *writers = w;
}

struct lws **collect_wsis(int *out_count) {
    *out_count = 0;
    pthread_mutex_lock(&clients_mutex);
    int count = 0;
    struct client *p = clients_head;
    while (p) { count++; p = p->next; }
    if (count == 0) { pthread_mutex_unlock(&clients_mutex); return NULL; }
    struct lws **arr = malloc(sizeof(struct lws *) * count);
    if (!arr) { pthread_mutex_unlock(&clients_mutex); return NULL; }
    int i = 0;
    p = clients_head;
    while (p) {
        arr[i++] = p->wsi;
        p = p->next;
    }
    pthread_mutex_unlock(&clients_mutex);
    *out_count = count;
    return arr;
}
