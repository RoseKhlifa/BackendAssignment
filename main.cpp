#define ASIO_STANDALONE  //yong独立版 Asio
#include <crow.h>
#include <sqlite3.h>
#include <string>
#include <iostream>
#include "Functions.h"

sqlite3* db = nullptr;

void init_database() {
    int rc = sqlite3_open("users.db", &db); //返回值不是0就都错
    if (rc != SQLITE_OK) {
        std::cerr << "无法打开数据库: " << sqlite3_errmsg(db) << std::endl;
        std::exit(1);
    }

    const char* sql =
		"CREATE TABLE IF NOT EXISTS users ("   //创建表i
		"name TEXT PRIMARY KEY," //username
        "password TEXT NOT NULL,"//password
        "info TEXT NOT NULL"//info
        ");";

    char* errMsg = nullptr;
    rc = sqlite3_exec(db, sql, nullptr, nullptr, &errMsg);//
    if (rc != SQLITE_OK) {
        std::cerr << "创建表失败: " << errMsg << std::endl;
		sqlite3_free(errMsg);//必须释放
        std::exit(1);
    }

    std::cout << "[+]["<<Function::GetTimeHMSS()<<"]数据库初始化完成。" << std::endl;
}
bool save_user(const std::string& name,const std::string& password,const std::string& info) 
{
    const char* sql = "INSERT INTO users (name, password, info) VALUES (?, ?, ?);"; //sql插入
    sqlite3_stmt* stmt = nullptr;//
    int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr);
    if (rc != SQLITE_OK) {
        std::cerr << "预处理插入语句失败: " << sqlite3_errmsg(db) << std::endl;
        return false;
    }
    
    sqlite3_bind_text(stmt, 1, name.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 2, password.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 3, info.c_str(), -1, SQLITE_TRANSIENT);

    rc = sqlite3_step(stmt);
    bool ok = (rc == SQLITE_DONE);
    if (!ok) {
        std::cerr << "插入用户失败: " << sqlite3_errmsg(db) << std::endl;
    }
    sqlite3_finalize(stmt);
    return ok;
}
std::string check_user(const std::string& name,const std::string& password) 
{
    const char* sql = "SELECT password, info FROM users WHERE name = ?;";
    sqlite3_stmt* stmt = nullptr;
    int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr);
    if (rc != SQLITE_OK) {
        std::cerr << "预处理查询语句失败: " << sqlite3_errmsg(db) << std::endl;
        return "failed";
    }

    sqlite3_bind_text(stmt, 1, name.c_str(), -1, SQLITE_TRANSIENT);

    rc = sqlite3_step(stmt);
    if (rc == SQLITE_ROW) {
        const unsigned char* db_pwd = sqlite3_column_text(stmt, 0);
        const unsigned char* db_info = sqlite3_column_text(stmt, 1);

        std::string pwd_str = reinterpret_cast<const char*>(db_pwd);
        std::string info_str = reinterpret_cast<const char*>(db_info);

        sqlite3_finalize(stmt);

        if (pwd_str == password) {
            return info_str;      
        }
        else {
            return "failed";      
        }
    }
    else {
        // 没查到行 或 其他情况
        sqlite3_finalize(stmt);
        return "failed";
    }
}

int main() {
    init_database();
    crow::SimpleApp app;
    //hello GET
    CROW_ROUTE(app, "/hello").methods("GET"_method) //这个方法可默认(GET
        ([]() {
        return "hello";
            });
    //resigner POST
    CROW_ROUTE(app, "/resigner").methods("POST"_method)
        ([](const crow::request& req) {
        auto body = crow::json::load(req.body);
        if (!body) {
            return crow::response(400, "failed");
        }
        //解析下json
        std::string name = body["name"].s();
        std::string password = body["password"].s();
        std::string info = body["info"].s();

        bool ok = save_user(name, password, info);
        if (ok) {
            return crow::response("ok");
        }
        else {
            return crow::response("failed");
        }
            });
    //login POST
    CROW_ROUTE(app, "/login").methods("POST"_method)
        ([](const crow::request& req) {
        auto body = crow::json::load(req.body);
        if (!body) {
            return crow::response(400, "failed");
        }

        std::string name = body["name"].s();
        std::string password = body["password"].s();

        std::string result = check_user(name, password);
        return crow::response(result);
            });
    if (Function::printSlogan())
    {
        std::cout << "[+][" << Function::GetTimeHMSS() << "]Server running at http://127.0.0.1:11451\n";
    }
    app.port(11451).bindaddr("127.0.0.1").multithreaded().run();
    sqlite3_close(db);
    return 0;
}