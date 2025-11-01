#ifndef DATABASE_H
#define DATABASE_H

#include <sqlite3.h>

int init_db(const char *filename);
void close_db(void);
int db_insert_message(const char *username, const char *message);
char *db_get_history_snapshot(int limit);

#endif /* DATABASE_H */
