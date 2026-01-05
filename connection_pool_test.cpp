#include <gtest/gtest.h>
#include "connection_pool.h"
#include "connection.h"

TEST(connection, connection_success) {
    ConnectionPool pool("172.22.9.223",3306,"chat_system","root","root",3,5);
    Connection con(pool);
    char sql[128];
    sprintf(sql,"insert into user_info (nickname,password,school) values ('%s','%s','%s');","test","test","test");
    bool ret=con.insert_delete_update(sql);
    EXPECT_EQ(ret,true);
    auto query_res=con.query("select * from user_info;");
    EXPECT_TRUE(query_res->_is_success);
}
