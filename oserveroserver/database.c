#include "database.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static sqlite3 *db = NULL;
static sqlite3_stmt *insert_stmt = NULL;
static sqlite3_stmt *select_stmt = NULL;

int init_db(const char *filename) {
    int rc = sqlite3_open(filename, &db);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Cannot open sqlite db '%s': %s\n", filename, sqlite3_errmsg(db));
        return -1;
    }
    char *errmsg = NULL;
    rc = sqlite3_exec(db, "PRAGMA journal_mode=WAL;", NULL, NULL, &errmsg);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Warning: failed to set WAL mode: %s\n", errmsg ? errmsg : "unknown");
        sqlite3_free(errmsg);
    }
    const char *create_sql =
        "CREATE TABLE IF NOT EXISTS messages ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT, "
        "username TEXT NOT NULL, "
        "message TEXT NOT NULL, "
        "ts DATETIME DEFAULT (strftime('%Y-%m-%d %H:%M:%f','now'))"
        ");";
    rc = sqlite3_exec(db, create_sql, NULL, NULL, &errmsg);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Failed to create table: %s\n", errmsg ? errmsg : "unknown");
        sqlite3_free(errmsg);
        sqlite3_close(db);
        db = NULL;
        return -1;
    }

    rc = sqlite3_exec(db, "DELETE FROM messages;", NULL, NULL, &errmsg);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Failed to clear table: %s\n", errmsg ? errmsg : "unknown");
        sqlite3_free(errmsg);
    }

    const char *insert_sql = "INSERT INTO messages (username, message) VALUES (?, ?);";
    rc = sqlite3_prepare_v2(db, insert_sql, -1, &insert_stmt, NULL);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Failed to prepare insert stmt: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        db = NULL;
        return -1;
    }
    const char *select_sql =
        "SELECT username, message, ts FROM messages "
        "ORDER BY id DESC LIMIT ?;";
    rc = sqlite3_prepare_v2(db, select_sql, -1, &select_stmt, NULL);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Failed to prepare select stmt: %s\n", sqlite3_errmsg(db));
        sqlite3_finalize(insert_stmt);
        insert_stmt = NULL;
        sqlite3_close(db);
        db = NULL;
        return -1;
    }
    return 0;
}

void close_db() {
    if (insert_stmt) { sqlite3_finalize(insert_stmt); insert_stmt = NULL; }
    if (select_stmt) { sqlite3_finalize(select_stmt); select_stmt = NULL; }
    if (db) { sqlite3_close(db); db = NULL; }
}

int db_insert_message(const char *username, const char *message) {
    if (!db || !insert_stmt) return -1;
    int rc;
    sqlite3_reset(insert_stmt);
    sqlite3_clear_bindings(insert_stmt);
    rc = sqlite3_bind_text(insert_stmt, 1, username ? username : "Anonymous", -1, SQLITE_TRANSIENT);
    if (rc != SQLITE_OK) return -1;
    rc = sqlite3_bind_text(insert_stmt, 2, message ? message : "", -1, SQLITE_TRANSIENT);
    if (rc != SQLITE_OK) return -1;
    rc = sqlite3_step(insert_stmt);
    if (rc != SQLITE_DONE) {
        fprintf(stderr, "Failed to insert message: %s\n", sqlite3_errmsg(db));
        return -1;
    }
    return 0;
}

char *db_get_history_snapshot(int limit) {
    if (!db || !select_stmt) return NULL;
    int rc;
    sqlite3_reset(select_stmt);
    sqlite3_clear_bindings(select_stmt);
    rc = sqlite3_bind_int(select_stmt, 1, limit);
    if (rc != SQLITE_OK) return NULL;
    size_t arr_cap = 64;
    size_t arr_len = 0;
    char **rows = malloc(sizeof(char*) * arr_cap);
    if (!rows) return NULL;
    while ((rc = sqlite3_step(select_stmt)) == SQLITE_ROW) {
        const unsigned char *uname = sqlite3_column_text(select_stmt, 0);
        const unsigned char *msg = sqlite3_column_text(select_stmt, 1);
        const char *u = uname ? (const char*)uname : "Anonymous";
        const char *m = msg ? (const char*)msg : "";
        size_t needed = strlen(u) + 2 + strlen(m) + 1;
        char *line = malloc(needed);
        if (!line) continue;
        snprintf(line, needed, "%s: %s", u, m);
        if (arr_len + 1 > arr_cap) {
            arr_cap *= 2;
            char **tmp = realloc(rows, sizeof(char*) * arr_cap);
            if (!tmp) break;
            rows = tmp;
        }
        rows[arr_len++] = line;
    }
    if (rc != SQLITE_DONE && rc != SQLITE_ROW) {}
    size_t total = 0;
    for (size_t i = 0; i < arr_len; ++i) total += strlen(rows[i]) + 1;
    char *out = malloc(total + 1);
    if (!out) {
        for (size_t i=0;i<arr_len;i++) free(rows[i]);
        free(rows);
        return NULL;
    }
    out[0] = '\0';
    for (ssize_t i = arr_len - 1; i >= 0; --i) {
        strcat(out, rows[i]);
        if (i > 0) strcat(out, "\n");
    }
    for (size_t i=0;i<arr_len;i++) free(rows[i]);
    free(rows);
    return out;
}
