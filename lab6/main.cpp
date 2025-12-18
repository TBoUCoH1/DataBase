#include <iostream>
#include <pqxx/pqxx>
#include <string>
#include <vector>
#include <iomanip>
#include <postgresql/libpq-fe.h>

using namespace std;

class PhilosophyDB {
private:
    string connection_string;

public:
    PhilosophyDB(const string& conn_str) : connection_string(conn_str) {}

    void execute_command(const string& sql, const string& desc) {
        try {
            pqxx::connection C(connection_string);
            pqxx::work W(C);
            W.exec(sql);
            W.commit();
            cout << "[SUCCESS] " << desc << endl;
        } catch (const exception &e) {
            cerr << "[ERROR] " << desc << ": " << e.what() << endl;
        }
    }

    void print_query_results(const string& sql, const string& title) {
        try {
            pqxx::connection C(connection_string);
            pqxx::nontransaction N(C);
            pqxx::result R(N.exec(sql));

            cout << "\n--- " << title << " ---" << endl;
            if (R.empty()) {
                cout << "No data found." << endl;
                return;
            }

            for (int col = 0; col < R.columns(); ++col) {
                cout << setw(20) << left << R.column_name(col);
            }
            cout << endl << string(R.columns() * 20, '-') << endl;

            for (const auto& row : R) {
                for (const auto& field : row) {
                    cout << setw(20) << left << field.c_str();
                }
                cout << endl;
            }
        } catch (const exception &e) {
            cerr << "Query execution error: " << e.what() << endl;
        }
    }
};


int main() {
    string conn_str = "dbname=philosophy_db user=postgres password=labpass host=localhost port=5433";
    PhilosophyDB db(conn_str);

    cout << "Starting Lab 6: Philosophy Database Manager...\n" << endl;

    // 1. Простой INSERT (Добавление данных)
    db.execute_command(
        "INSERT INTO authors (name, birth_year, school_id) VALUES ('Arthur Schopenhauer', 1788, 1);",
        "Inserting Schopenhauer"
    );

    // 2. UPDATE (Обновление данных)
    db.execute_command(
        "UPDATE works SET title = 'The Phenomenology of Spirit' WHERE title = 'Phenomenology of Spirit';",
        "Updating Hegel's book title"
    );

    // 3. Простой SELECT с WHERE (Фильтрация)
    db.print_query_results(
        "SELECT title, year_written FROM works WHERE year_written < 1800;",
        "Works written before 1800"
    );

    // 4. INNER JOIN (Связь двух таблиц: Авторы и их Школы)
    db.print_query_results(
        "SELECT a.name as Author, s.name as School, s.era "
        "FROM authors a "
        "JOIN schools s ON a.school_id = s.id;",
        "Authors and their Schools"
    );

    // 5. LEFT JOIN (Поиск авторов без зарегистрированных работ)
    db.print_query_results(
        "SELECT a.name FROM authors a "
        "LEFT JOIN works w ON a.id = w.author_id "
        "WHERE w.id IS NULL;",
        "Authors with no works in DB"
    );

    // 6. Агрегатная функция COUNT + GROUP BY (Статистика)
    db.print_query_results(
        "SELECT s.name, COUNT(a.id) as author_count "
        "FROM schools s "
        "JOIN authors a ON s.id = a.school_id "
        "GROUP BY s.name;",
        "Count of authors per school"
    );

    // 7. Сложный JOIN (3 таблицы) + Сортировка
    db.print_query_results(
        "SELECT p.name as Publisher, w.title as Work, a.name as Author "
        "FROM editions e "
        "JOIN works w ON e.work_id = w.id "
        "JOIN publishers p ON e.publisher_id = p.id "
        "JOIN authors a ON w.author_id = a.id "
        "ORDER BY p.name;",
        "Publishing History"
    );

    // 8. HAVING (Фильтрация по агрегированным данным)
    db.print_query_results(
        "SELECT s.name, COUNT(a.id) "
        "FROM schools s "
        "JOIN authors a ON s.id = a.school_id "
        "GROUP BY s.name "
        "HAVING COUNT(a.id) > 1;",
        "Schools with > 1 author"
    );

    // 9. Подзапрос (Subquery)
    db.print_query_results(
        "SELECT title, year_written FROM works "
        "WHERE author_id IN (SELECT id FROM authors WHERE birth_year > 1900);",
        "Works by modern authors (>1900)"
    );

    // 10. DELETE (Удаление данных)
    db.execute_command(
        "DELETE FROM authors WHERE name = 'Arthur Schopenhauer';",
        "Cleaning up: Deleting Schopenhauer"
    );

    return 0;
}

