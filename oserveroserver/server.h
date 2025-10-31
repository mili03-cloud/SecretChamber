#ifndef SERVER_H
#define SERVER_H

#include <libwebsockets.h>

// Client management
void add_client(struct lws *wsi);
void remove_client(struct lws *wsi);
struct client* find_client(struct lws *wsi);
void count_roles(int *readers, int *writers);
struct lws **collect_wsis(int *out_count);

// Database functions
int init_db(const char *filename);
void close_db();
int db_insert_message(const char *username, const char *message);
char *db_get_history_snapshot(int limit);

// Messaging functions
void broadcast_text(const char *message);
void send_to_client(struct client *c, const char *msg);
void broadcast_counts();

// Role management
int active_readers();
int active_writers();
int can_admit_as_reader();
int can_admit_as_writer();

// WebSocket callback handlers
void handle_connect(struct lws *wsi);
void handle_receive(struct lws *wsi, void *in, size_t len);
void handle_close(struct lws *wsi);

// Message handlers
void handle_username_message(struct client *c, char *msg);
void handle_role_message(struct client *c, char *msg);
void handle_history_message(struct client *c);
void handle_chat_message(struct client *c, char *msg);


#endif // SERVER_H
