#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <libwebsockets.h>
#include "database.h"
#include "websocket.h"

#define PORT 8080

static const struct lws_protocols protocols[] = {
    {
        "chat-protocol",
        ws_callback,
        0,
        4096,
    },
    { NULL, NULL, 0, 0 }
};

int main(int argc, char **argv) {
    const char *dbfile = "chat_history.sqlite";
    if (argc > 1) dbfile = argv[1];
    if (init_db(dbfile) != 0) {
        fprintf(stderr, "Failed to initialize database. Exiting.\n");
        return 1;
    }
    struct lws_context_creation_info info;
    struct lws_context *context;
    memset(&info, 0, sizeof(info));
    info.port = PORT;
    info.protocols = protocols;
    info.gid = -1;
    info.uid = -1;

    context = lws_create_context(&info);
    if (!context) {
        fprintf(stderr, "lws init failed\n");
        close_db();
        return 1;
    }
    printf("Broadcast server (SQLite-backed) started on :%d\n", PORT);
    printf("DB file: %s\n", dbfile);
    printf("Waiting for connections...\n");
    int n = 0;
    while (n >= 0) {
        n = lws_service(context, 1000);
    }
    lws_context_destroy(context);
    close_db();
    return 0;
}
