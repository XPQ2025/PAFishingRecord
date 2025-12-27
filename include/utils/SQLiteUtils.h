//
// Created by XPQ on 2025/10/31.
//

#ifndef MODEL_SQLITEUTILS_H
#define MODEL_SQLITEUTILS_H

#include <QString>

extern const QString CONNECTION_NAME;

class SQLiteUtils
{
    public:
        /**
         * @brief 连接到数据库。在程序启动时调用一次即可。
         * @return true 连接成功, false 连接失败。
         */
        static bool connectToDatabase();

        /**
         * @brief 关闭数据库连接。在程序退出时调用。
         */
        static void closeDatabase();
};


#endif //MODEL_SQLITEUTILS_H