#include <gtest/gtest.h>

#include <algorithm>
#include <chrono>
#include <string>
#include <thread>
#include <unordered_set>
#include <vector>

#include "../lib/DataBase.h"
#include "../lib/InOutInterface.h"

namespace {
    std::string Execute(DataBase& data_base, const std::string& command, const std::vector<std::string>& args) {
        Response response = data_base.Execute(command, args);
        return inout_interface::FormatResponse(response);
    }

    Response ExecuteRaw(DataBase& data_base, const std::string& command, const std::vector<std::string>& args) {
        return data_base.Execute(command, args);
    }

    std::vector<std::string> GetBulkArrayValues(const Response& response) {
        const Array& array = std::get<Array>(response);
        std::vector<std::string> values;
        values.reserve(array.values.size());

        for (const auto& helper : array.values) {
            values.push_back(std::get<BulkString>(helper.response).value);
        }

        return values;
    }

    void ExpectArrayAsSet(const Response& response, const std::unordered_set<std::string>& expected) {
        std::vector<std::string> values = GetBulkArrayValues(response);
        std::unordered_set<std::string> actual(values.begin(), values.end());

        EXPECT_EQ(actual, expected);
        EXPECT_EQ(values.size(), expected.size());
    }
}


TEST(StringCommands, SetAndGet) {
    DataBase data_base;

    EXPECT_EQ(Execute(data_base, "SET", {"mykey", "Hello"}), "OK\n");
    EXPECT_EQ(Execute(data_base, "GET", {"mykey"}), "\"Hello\"\n");
    EXPECT_EQ(Execute(data_base, "GET", {"missing"}), "(nil)\n");
}

TEST(StringCommands, SetOverwritesAnyType) {
    DataBase data_base;

    EXPECT_EQ(Execute(data_base, "LPUSH", {"key", "one"}), "(integer) 1\n");
    EXPECT_EQ(Execute(data_base, "TYPE", {"key"}), "list\n");

    EXPECT_EQ(Execute(data_base, "SET", {"key", "string_value"}), "OK\n");
    EXPECT_EQ(Execute(data_base, "TYPE", {"key"}), "string\n");
    EXPECT_EQ(Execute(data_base, "GET", {"key"}), "\"string_value\"\n");
}

TEST(StringCommands, Strlen) {
    DataBase data_base;

    EXPECT_EQ(Execute(data_base, "STRLEN", {"mykey"}), "(integer) 0\n");
    EXPECT_EQ(Execute(data_base, "SET", {"mykey", "Hello"}), "OK\n");
    EXPECT_EQ(Execute(data_base, "STRLEN", {"mykey"}), "(integer) 5\n");
}

TEST(StringCommands, Append) {
    DataBase data_base;

    EXPECT_EQ(Execute(data_base, "APPEND", {"mykey", "Hello"}), "(integer) 5\n");
    EXPECT_EQ(Execute(data_base, "APPEND", {"mykey", " World"}), "(integer) 11\n");
    EXPECT_EQ(Execute(data_base, "GET", {"mykey"}), "\"Hello World\"\n");
}

TEST(StringCommands, ExpireAndTtl) {
    DataBase data_base;

    EXPECT_EQ(Execute(data_base, "TTL", {"mykey"}), "(integer) -2\n");
    EXPECT_EQ(Execute(data_base, "SET", {"mykey", "Hello"}), "OK\n");
    EXPECT_EQ(Execute(data_base, "TTL", {"mykey"}), "(integer) -1\n");
    EXPECT_EQ(Execute(data_base, "EXPIRE", {"mykey", "10"}), "(integer) 1\n");

    Response response = ExecuteRaw(data_base, "TTL", {"mykey"});
    ASSERT_TRUE(std::holds_alternative<Number>(response));
    EXPECT_GE(std::get<Number>(response).value, 0);
    EXPECT_LE(std::get<Number>(response).value, 10);

    EXPECT_EQ(Execute(data_base, "EXPIRE", {"missing", "10"}), "(integer) 0\n");
}

TEST(StringCommands, StringWrongType) {
    DataBase data_base;

    EXPECT_EQ(Execute(data_base, "LPUSH", {"list", "a"}), "(integer) 1\n");
    EXPECT_EQ(Execute(data_base, "GET", {"list"}), "(error) WRONGTYPE Operation against a key holding the wrong kind of value\n");
    EXPECT_EQ(Execute(data_base, "STRLEN", {"list"}), "(error) WRONGTYPE Operation against a key holding the wrong kind of value\n");
    EXPECT_EQ(Execute(data_base, "APPEND", {"list", "x"}), "(error) WRONGTYPE Operation against a key holding the wrong kind of value\n");
}


TEST(ListCommands, LpushRpushLlenAndLrange) {
    DataBase data_base;

    EXPECT_EQ(Execute(data_base, "LPUSH", {"mylist", "World"}), "(integer) 1\n");
    EXPECT_EQ(Execute(data_base, "LPUSH", {"mylist", "Hello"}), "(integer) 2\n");
    EXPECT_EQ(Execute(data_base, "RPUSH", {"mylist", "Again"}), "(integer) 3\n");
    EXPECT_EQ(Execute(data_base, "LLEN", {"mylist"}), "(integer) 3\n");
    EXPECT_EQ(Execute(data_base, "LRANGE", {"mylist", "0", "-1"}),
              "1) \"Hello\"\n"
              "2) \"World\"\n"
              "3) \"Again\"\n");
}

TEST(ListCommands, LpopAndRpop) {
    DataBase data_base;

    EXPECT_EQ(Execute(data_base, "RPUSH", {"mylist", "one", "two", "three", "four"}), "(integer) 4\n");
    EXPECT_EQ(Execute(data_base, "LPOP", {"mylist"}), "\"one\"\n");
    EXPECT_EQ(Execute(data_base, "RPOP", {"mylist", "2"}),
              "1) \"four\"\n"
              "2) \"three\"\n");
    EXPECT_EQ(Execute(data_base, "LRANGE", {"mylist", "0", "-1"}), "1) \"two\"\n");
}

TEST(ListCommands, Lindex) {
    DataBase data_base;

    EXPECT_EQ(Execute(data_base, "LPUSH", {"mylist", "World"}), "(integer) 1\n");
    EXPECT_EQ(Execute(data_base, "LPUSH", {"mylist", "Hello"}), "(integer) 2\n");

    EXPECT_EQ(Execute(data_base, "LINDEX", {"mylist", "0"}), "\"Hello\"\n");
    EXPECT_EQ(Execute(data_base, "LINDEX", {"mylist", "-1"}), "\"World\"\n");
    EXPECT_EQ(Execute(data_base, "LINDEX", {"mylist", "10"}), "(nil)\n");
}

TEST(ListCommands, Lset) {
    DataBase data_base;

    EXPECT_EQ(Execute(data_base, "RPUSH", {"mylist", "one", "two", "three"}), "(integer) 3\n");
    EXPECT_EQ(Execute(data_base, "LSET", {"mylist", "0", "four"}), "OK\n");
    EXPECT_EQ(Execute(data_base, "LSET", {"mylist", "-2", "five"}), "OK\n");
    EXPECT_EQ(Execute(data_base, "LRANGE", {"mylist", "0", "-1"}),
              "1) \"four\"\n"
              "2) \"five\"\n"
              "3) \"three\"\n");
    EXPECT_EQ(Execute(data_base, "LSET", {"mylist", "10", "bad"}), "(error) ERR index out of range\n");
}

TEST(ListCommands, Linsert) {
    DataBase data_base;

    EXPECT_EQ(Execute(data_base, "RPUSH", {"mylist", "Hello", "World"}), "(integer) 2\n");
    EXPECT_EQ(Execute(data_base, "LINSERT", {"mylist", "BEFORE", "World", "There"}), "(integer) 3\n");
    EXPECT_EQ(Execute(data_base, "LINSERT", {"mylist", "AFTER", "World", "Again"}), "(integer) 4\n");
    EXPECT_EQ(Execute(data_base, "LRANGE", {"mylist", "0", "-1"}),
              "1) \"Hello\"\n"
              "2) \"There\"\n"
              "3) \"World\"\n"
              "4) \"Again\"\n");
    EXPECT_EQ(Execute(data_base, "LINSERT", {"mylist", "BEFORE", "missing", "x"}), "(integer) -1\n");
}

TEST(ListCommands, ListMissingKeysAndWrongType) {
    DataBase data_base;

    EXPECT_EQ(Execute(data_base, "LLEN", {"missing"}), "(integer) 0\n");
    EXPECT_EQ(Execute(data_base, "LRANGE", {"missing", "0", "-1"}), "(empty array)\n");
    EXPECT_EQ(Execute(data_base, "LPOP", {"missing"}), "(nil)\n");
    EXPECT_EQ(Execute(data_base, "LINDEX", {"missing", "0"}), "(nil)\n");
    EXPECT_EQ(Execute(data_base, "LSET", {"missing", "0", "x"}), "(error) ERR no such key\n");

    EXPECT_EQ(Execute(data_base, "SET", {"str", "hello"}), "OK\n");
    EXPECT_EQ(Execute(data_base, "LLEN", {"str"}), "(error) WRONGTYPE Operation against a key holding the wrong kind of value\n");
}


TEST(SetCommands, SaddScardSismemberAndSmembers) {
    DataBase data_base;

    EXPECT_EQ(Execute(data_base, "SADD", {"myset", "Hello"}), "(integer) 1\n");
    EXPECT_EQ(Execute(data_base, "SADD", {"myset", "World"}), "(integer) 1\n");
    EXPECT_EQ(Execute(data_base, "SADD", {"myset", "World"}), "(integer) 0\n");
    EXPECT_EQ(Execute(data_base, "SCARD", {"myset"}), "(integer) 2\n");
    EXPECT_EQ(Execute(data_base, "SISMEMBER", {"myset", "Hello"}), "(integer) 1\n");
    EXPECT_EQ(Execute(data_base, "SISMEMBER", {"myset", "Missing"}), "(integer) 0\n");

    Response response = ExecuteRaw(data_base, "SMEMBERS", {"myset"});
    ExpectArrayAsSet(response, {"Hello", "World"});
}

TEST(SetCommands, Srem) {
    DataBase data_base;

    EXPECT_EQ(Execute(data_base, "SADD", {"myset", "one", "two", "three"}), "(integer) 3\n");
    EXPECT_EQ(Execute(data_base, "SREM", {"myset", "one", "four"}), "(integer) 1\n");

    Response response = ExecuteRaw(data_base, "SMEMBERS", {"myset"});
    ExpectArrayAsSet(response, {"two", "three"});
}

TEST(SetCommands, SunionSinterAndSdiff) {
    DataBase data_base;

    EXPECT_EQ(Execute(data_base, "SADD", {"key1", "a", "b", "c", "d"}), "(integer) 4\n");
    EXPECT_EQ(Execute(data_base, "SADD", {"key2", "c"}), "(integer) 1\n");
    EXPECT_EQ(Execute(data_base, "SADD", {"key3", "a", "c", "e"}), "(integer) 3\n");

    ExpectArrayAsSet(ExecuteRaw(data_base, "SINTER", {"key1", "key2", "key3"}), {"c"});
    ExpectArrayAsSet(ExecuteRaw(data_base, "SUNION", {"key1", "key2", "key3"}), {"a", "b", "c", "d", "e"});
    ExpectArrayAsSet(ExecuteRaw(data_base, "SDIFF", {"key1", "key2", "key3"}), {"b", "d"});
}

TEST(SetCommands, Smove) {
    DataBase data_base;

    EXPECT_EQ(Execute(data_base, "SADD", {"source", "one", "two"}), "(integer) 2\n");
    EXPECT_EQ(Execute(data_base, "SADD", {"destination", "three"}), "(integer) 1\n");
    EXPECT_EQ(Execute(data_base, "SMOVE", {"source", "destination", "one"}), "(integer) 1\n");
    EXPECT_EQ(Execute(data_base, "SMOVE", {"source", "destination", "missing"}), "(integer) 0\n");

    ExpectArrayAsSet(ExecuteRaw(data_base, "SMEMBERS", {"source"}), {"two"});
    ExpectArrayAsSet(ExecuteRaw(data_base, "SMEMBERS", {"destination"}), {"one", "three"});
}

TEST(SetCommands, SetMissingKeysAndWrongType) {
    DataBase data_base;

    EXPECT_EQ(Execute(data_base, "SCARD", {"missing"}), "(integer) 0\n");
    EXPECT_EQ(Execute(data_base, "SISMEMBER", {"missing", "x"}), "(integer) 0\n");
    EXPECT_EQ(Execute(data_base, "SMEMBERS", {"missing"}), "(empty array)\n");
    EXPECT_EQ(Execute(data_base, "SINTER", {"missing"}), "(empty array)\n");
    EXPECT_EQ(Execute(data_base, "SDIFF", {"missing", "other"}), "(empty array)\n");

    EXPECT_EQ(Execute(data_base, "SET", {"str", "hello"}), "OK\n");
    EXPECT_EQ(Execute(data_base, "SADD", {"str", "x"}), "(error) WRONGTYPE Operation against a key holding the wrong kind of value\n");
}


TEST(GeoCommands, GeoaddAndGeopos) {
    DataBase data_base;

    EXPECT_EQ(Execute(data_base, "GEOADD", {"Sicily", "13.361389", "38.115556", "Palermo", "15.087269", "37.502669", "Catania"}), "(integer) 2\n");

    EXPECT_EQ(Execute(data_base, "GEOPOS", {"Sicily", "Palermo", "Catania", "Missing"}),
              "1) 1) \"13.361389\"\n"
              "   2) \"38.115556\"\n"
              "2) 1) \"15.087269\"\n"
              "   2) \"37.502669\"\n"
              "3) (nil)\n");
}

TEST(GeoCommands, Geodist) {
    DataBase data_base;

    EXPECT_EQ(Execute(data_base, "GEOADD", {"Sicily", "13.361389", "38.115556", "Palermo", "15.087269", "37.502669", "Catania"}), "(integer) 2\n");

    Response response = ExecuteRaw(data_base, "GEODIST", {"Sicily", "Palermo", "Catania", "km"});
    ASSERT_TRUE(std::holds_alternative<BulkString>(response));

    double distance = std::stod(std::get<BulkString>(response).value);
    EXPECT_GT(distance, 160.0);
    EXPECT_LT(distance, 170.0);

    EXPECT_EQ(Execute(data_base, "GEODIST", {"Sicily", "Palermo", "Missing", "km"}), "(nil)\n");
}

TEST(GeoCommands, Geosearch) {
    DataBase data_base;

    EXPECT_EQ(Execute(data_base, "GEOADD", {"cities", "30.3158", "59.9398", "spb", "37.6173", "55.7558", "moscow", "24.9384", "60.1699", "helsinki"}), "(integer) 3\n");

    EXPECT_EQ(Execute(data_base, "GEOSEARCH", {"cities", "FROMLONLAT", "30.3158", "59.9398", "BYRADIUS", "1000", "km", "ASC"}),
              "1) \"spb\"\n"
              "2) \"helsinki\"\n"
              "3) \"moscow\"\n");

    EXPECT_EQ(Execute(data_base, "GEOSEARCH", {"cities", "FROMLONLAT", "30.3158", "59.9398", "BYRADIUS", "1000", "km", "DESC", "COUNT", "2"}),
              "1) \"moscow\"\n"
              "2) \"helsinki\"\n");
}

TEST(GeoCommands, Geosearchstore) {
    DataBase data_base;

    EXPECT_EQ(Execute(data_base, "GEOADD", {"cities", "30.3158", "59.9398", "spb", "37.6173", "55.7558", "moscow", "24.9384", "60.1699", "helsinki"}), "(integer) 3\n");
    EXPECT_EQ(Execute(data_base, "GEOSEARCHSTORE", {"near_spb", "cities", "FROMLONLAT", "30.3158", "59.9398", "BYRADIUS", "1000", "km", "ASC"}), "(integer) 3\n");
    EXPECT_EQ(Execute(data_base, "TYPE", {"near_spb"}), "zset\n");
    EXPECT_EQ(Execute(data_base, "GEOPOS", {"near_spb", "spb", "helsinki", "moscow"}),
              "1) 1) \"30.3158\"\n"
              "   2) \"59.9398\"\n"
              "2) 1) \"24.9384\"\n"
              "   2) \"60.1699\"\n"
              "3) 1) \"37.6173\"\n"
              "   2) \"55.7558\"\n");
}

TEST(GeoCommands, GeoMissingKeysAndWrongType) {
    DataBase data_base;

    EXPECT_EQ(Execute(data_base, "GEOPOS", {"missing", "point"}), "1) (nil)\n");
    EXPECT_EQ(Execute(data_base, "GEODIST", {"missing", "a", "b", "km"}), "(nil)\n");
    EXPECT_EQ(Execute(data_base, "GEOSEARCH", {"missing", "FROMLONLAT", "0", "0", "BYRADIUS", "10", "km"}), "(empty array)\n");

    EXPECT_EQ(Execute(data_base, "SET", {"str", "hello"}), "OK\n");
    EXPECT_EQ(Execute(data_base, "GEOADD", {"str", "1", "1", "point"}), "(error) WRONGTYPE Operation against a key holding the wrong kind of value\n");
}


TEST(BaseCommands, TypeExistsDelDbsizeAndFlushdb) {
    DataBase data_base;

    EXPECT_EQ(Execute(data_base, "TYPE", {"missing"}), "none\n");
    EXPECT_EQ(Execute(data_base, "SET", {"str", "hello"}), "OK\n");
    EXPECT_EQ(Execute(data_base, "LPUSH", {"list", "one"}), "(integer) 1\n");
    EXPECT_EQ(Execute(data_base, "SADD", {"set", "one"}), "(integer) 1\n");
    EXPECT_EQ(Execute(data_base, "GEOADD", {"geo", "1", "1", "point"}), "(integer) 1\n");

    EXPECT_EQ(Execute(data_base, "TYPE", {"str"}), "string\n");
    EXPECT_EQ(Execute(data_base, "TYPE", {"list"}), "list\n");
    EXPECT_EQ(Execute(data_base, "TYPE", {"set"}), "set\n");
    EXPECT_EQ(Execute(data_base, "TYPE", {"geo"}), "zset\n");
    EXPECT_EQ(Execute(data_base, "EXISTS", {"str", "list", "missing"}), "(integer) 2\n");
    EXPECT_EQ(Execute(data_base, "DBSIZE", {}), "(integer) 4\n");
    EXPECT_EQ(Execute(data_base, "DEL", {"str", "missing"}), "(integer) 1\n");
    EXPECT_EQ(Execute(data_base, "DBSIZE", {}), "(integer) 3\n");
    EXPECT_EQ(Execute(data_base, "FLUSHDB", {}), "OK\n");
    EXPECT_EQ(Execute(data_base, "DBSIZE", {}), "(integer) 0\n");
}

TEST(BaseCommands, Keys) {
    DataBase data_base;

    EXPECT_EQ(Execute(data_base, "SET", {"name", "Daniil"}), "OK\n");
    EXPECT_EQ(Execute(data_base, "SET", {"number", "10"}), "OK\n");
    EXPECT_EQ(Execute(data_base, "SET", {"city", "spb"}), "OK\n");

    ExpectArrayAsSet(ExecuteRaw(data_base, "KEYS", {"n*"}), {"name", "number"});
    ExpectArrayAsSet(ExecuteRaw(data_base, "KEYS", {"????"}), {"name", "city"});
    ExpectArrayAsSet(ExecuteRaw(data_base, "KEYS", {"*"}), {"name", "number", "city"});
}

TEST(BaseCommands, ConfigAndMemoryUsage) {
    DataBase data_base;

    EXPECT_EQ(Execute(data_base, "CONFIG", {"GET", "maxmemory"}),
              "1) \"maxmemory\"\n"
              "2) \"0\"\n");
    EXPECT_EQ(Execute(data_base, "CONFIG", {"SET", "maxmemory", "1kb"}), "OK\n");
    EXPECT_EQ(Execute(data_base, "CONFIG", {"GET", "maxmemory"}),
              "1) \"maxmemory\"\n"
              "2) \"1024\"\n");

    EXPECT_EQ(Execute(data_base, "SET", {"key", "value"}), "OK\n");

    Response memory_response = ExecuteRaw(data_base, "MEMORY", {"USAGE", "key"});
    ASSERT_TRUE(std::holds_alternative<Number>(memory_response));
    EXPECT_GT(std::get<Number>(memory_response).value, 0);

    EXPECT_EQ(Execute(data_base, "MEMORY", {"USAGE", "missing"}), "(nil)\n");
}

TEST(BaseCommands, MaxmemoryZeroMeansNoLimit) {
    DataBase data_base;

    EXPECT_EQ(Execute(data_base, "CONFIG", {"SET", "maxmemory", "1"}), "OK\n");
    EXPECT_EQ(Execute(data_base, "SET", {"key", "value_that_is_too_big"}), "(error) OOM command not allowed when used memory > 'maxmemory'\n");

    EXPECT_EQ(Execute(data_base, "CONFIG", {"SET", "maxmemory", "0"}), "OK\n");
    EXPECT_EQ(Execute(data_base, "SET", {"key", "value_that_is_now_allowed"}), "OK\n");
}

TEST(BaseCommands, UnknownCommandAndWrongArguments) {
    DataBase data_base;

    EXPECT_EQ(Execute(data_base, "UNKNOWN", {}), "(error) ERR unknown command 'UNKNOWN'\n");
    EXPECT_EQ(Execute(data_base, "SET", {"only_key"}), "(error) ERR wrong number of arguments for 'set' command\n");
    EXPECT_EQ(Execute(data_base, "LPOP", {"list", "-1"}), "(error) ERR value is out of range, must be positive\n");
    EXPECT_EQ(Execute(data_base, "GEOADD", {"geo", "abc", "1", "point"}), "(error) ERR value is not a valid float\n");
    EXPECT_EQ(Execute(data_base, "GEODIST", {"geo", "a", "b", "badunit"}), "(error) ERR unsupported unit provided. Please use m, km, ft, mi\n");
}
