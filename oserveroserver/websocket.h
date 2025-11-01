#ifndef WEBSOCKET_H
#define WEBSOCKET_H

#include <libwebsockets.h>
#include "client.h"

#define MAX_MSG_LEN 4096
#define HISTORY_LIMIT 500

extern int ws_callback(struct lws *wsi, enum lws_callback_reasons reason, void *user, void *in, size_t len);
void broadcast_text(const char *message);

#endif /* WEBSOCKET_H */
