#ifndef CLIENT_H
#define CLIENT_H

#include <libwebsockets.h>

#define MAX_NAME_LEN 64
#define MAX_ROLE_LEN 16

struct client {
    struct lws *wsi;
    char username[MAX_NAME_LEN];
    char role[MAX_ROLE_LEN]; // "READER", "WRITER" or "NONE"
    struct client *next;
};

void add_client(struct lws *wsi);
void remove_client(struct lws *wsi);
struct client* find_client(struct lws *wsi);
void count_roles(int *readers, int *writers);
struct lws **collect_wsis(int *out_count);

#endif /* CLIENT_H */
