#include "DataBase.h"
#include "Commands.h"
#include <cctype>
#include <string>


namespace {
    std::string ToUpper(std::string str) {
        for (char& sym : str) {
            sym = static_cast<char>(std::toupper(static_cast<unsigned char>(sym)));
        }

        return str;
    }
}


DataBase::DataBase() {
    RegisterBaseCommands();
    RegisterStringCommands();
    RegisterListCommands();
    RegisterSetCommands();
    RegisterGeoCommands();
}

DataBase::DataBase(size_t max_memory) 
: DataBase() {
    data_storage_.SetMemoryLimit(max_memory);
}

Response DataBase::Execute(const std::string& command_name, const std::vector<std::string>& args) {
    return command_register_.Execute(ToUpper(command_name), data_storage_, args);
}

void DataBase::RegisterBaseCommands() {
    command_register_.Add("TYPE", ExecuteType);
    command_register_.Add("DEL", ExecuteDel);
    command_register_.Add("EXISTS", ExecuteExists);
    command_register_.Add("KEYS", ExecuteKeys);
    command_register_.Add("FLUSHDB", ExecuteFlushDB);
    command_register_.Add("CONFIG", ExecuteConfig);
    command_register_.Add("DBSIZE", ExecuteDBSize);
    command_register_.Add("MEMORY", ExecuteMemory);
}

void DataBase::RegisterStringCommands() {
    command_register_.Add("SET", ExecuteSet);
    command_register_.Add("GET", ExecuteGet);
    command_register_.Add("STRLEN", ExecuteStrlen);
    command_register_.Add("APPEND", ExecuteAppend);
    command_register_.Add("EXPIRE", ExecuteExpire);
    command_register_.Add("TTL", ExecuteTtl);
}

void DataBase::RegisterListCommands() {
    command_register_.Add("LPUSH", ExecuteLpush);
    command_register_.Add("RPUSH", ExecuteRpush);
    command_register_.Add("LPOP", ExecuteLpop);
    command_register_.Add("RPOP", ExecuteRpop);
    command_register_.Add("LLEN", ExecuteLlen);
    command_register_.Add("LRANGE", ExecuteLrange);
    command_register_.Add("LINDEX", ExecuteLindex);
    command_register_.Add("LSET", ExecuteLset);
    command_register_.Add("LINSERT", ExecuteLinsert);
}

void DataBase::RegisterSetCommands() {
    command_register_.Add("SADD", ExecuteSadd);
    command_register_.Add("SREM", ExecuteSrem);
    command_register_.Add("SISMEMBER", ExecuteSismember);
    command_register_.Add("SMEMBERS", ExecuteSmembers);
    command_register_.Add("SCARD", ExecuteScard);
    command_register_.Add("SUNION", ExecuteSunion);
    command_register_.Add("SINTER", ExecuteSinter);
    command_register_.Add("SDIFF", ExecuteSdiff);
    command_register_.Add("SMOVE", ExecuteSmove);
}

void DataBase::RegisterGeoCommands() {
    command_register_.Add("GEOADD", ExecuteGeoadd);
    command_register_.Add("GEOPOS", ExecuteGeopos);
    command_register_.Add("GEODIST", ExecuteGeodist);
    command_register_.Add("GEOSEARCH", ExecuteGeosearch);
    command_register_.Add("GEOSEARCHSTORE", ExecuteGeosearchstore);
}
