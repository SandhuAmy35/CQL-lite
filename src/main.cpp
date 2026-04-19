#include <iostream>
#include <string>
#include "../include/db.h"

using namespace std;
using namespace godbms;

int main() {
    cout << "====================================\n";
    cout << "         CppDBMS Terminal           \n";
    cout << "====================================\n";

    // Initialize the database engine
    Database db("database.db");
    string query;

    while (true) {
        cout << "db> ";
        getline(cin, query);

        if (query == "exit" || query == "quit") {
            cout << "Shutting down gracefully..." << endl;
            break;
        }

        if (!query.empty()) {
            db.execute_query(query);
        }
    }

    return 0;
}
