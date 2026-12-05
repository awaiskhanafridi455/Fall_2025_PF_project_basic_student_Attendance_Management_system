
#include <iostream>
#include "external/sqlite/sqlite3.h"

using namespace std;

int main()
{
    cout << "Starting SQLite test..." << endl;

    sqlite3 *db = nullptr;

    int result = sqlite3_open("data/test.db", &db);

    if (result == SQLITE_OK)
    {
        cout << "SQLite connected successfully!" << endl;
        cout << "SQLite Version: " << sqlite3_libversion() << endl;
        cout << "Database created successfully!" << endl;
    }
    else
    {
        cout << "Database connection failed!" << endl;

        if (db != nullptr)
            cout << sqlite3_errmsg(db) << endl;
    }

    if (db != nullptr)
        sqlite3_close(db);

    return 0;
}
