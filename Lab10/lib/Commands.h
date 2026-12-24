#pragma once
#include "Commands.h"
#include "Response.h"
#include "DataStorage.h"
#include <vector>
#include <string>
#include <algorithm>
#include <span>



Response ExecuteType(DataStorage& db, const std::vector<std::string>& args);
Response ExecuteDel(DataStorage& db, const std::vector<std::string>& args);
Response ExecuteExists(DataStorage& db, const std::vector<std::string>& args);
Response ExecuteKeys(DataStorage& db, const std::vector<std::string>& args);
Response ExecuteFlushDB(DataStorage& db, const std::vector<std::string>& args);
Response ExecuteConfigSet(DataStorage& db, const std::span<const std::string>& args);
Response ExecuteConfigGet(DataStorage& db, const std::span<const std::string>& args);
Response ExecuteConfig(DataStorage& db, const std::vector<std::string>& args);
Response ExecuteDBSize(DataStorage& db, const std::vector<std::string>& args);
Response ExecuteMemoryUsage(DataStorage& db, const std::span<const std::string>& args);
Response ExecuteMemory(DataStorage& db, const std::vector<std::string>& args);


Response ExecuteLpush(DataStorage& db, const std::vector<std::string>& args);
Response ExecuteRpush(DataStorage& db, const std::vector<std::string>& args);
Response ExecuteLpop(DataStorage& db, const std::vector<std::string>& args);
Response ExecuteRpop(DataStorage& db, const std::vector<std::string>& args);
Response ExecuteLlen(DataStorage& db, const std::vector<std::string>& args);
Response ExecuteLrange(DataStorage& db, const std::vector<std::string>& args);
Response ExecuteLindex(DataStorage& db, const std::vector<std::string>& args);
Response ExecuteLset(DataStorage& db, const std::vector<std::string>& args);
Response ExecuteLinsert(DataStorage& db, const std::vector<std::string>& args);


Response ExecuteSet(DataStorage& db, const std::vector<std::string>& args);
Response ExecuteGet(DataStorage& db, const std::vector<std::string>& args);
Response ExecuteStrlen(DataStorage& db, const std::vector<std::string>& args);
Response ExecuteAppend(DataStorage& db, const std::vector<std::string>& args);
Response ExecuteExpire(DataStorage& db, const std::vector<std::string>& args);
Response ExecuteTtl(DataStorage& db, const std::vector<std::string>& args);


Response ExecuteSadd(DataStorage& db, const std::vector<std::string>& args);
Response ExecuteSrem(DataStorage& db, const std::vector<std::string>& args);
Response ExecuteSismember(DataStorage& db, const std::vector<std::string>& args);
Response ExecuteSmembers(DataStorage& db, const std::vector<std::string>& args);
Response ExecuteScard(DataStorage& db, const std::vector<std::string>& args);
Response ExecuteSunion(DataStorage& db, const std::vector<std::string>& args);
Response ExecuteSinter(DataStorage& db, const std::vector<std::string>& args);
Response ExecuteSdiff(DataStorage& db, const std::vector<std::string>& args);
Response ExecuteSmove(DataStorage& db, const std::vector<std::string>& args);


Response ExecuteGeoadd(DataStorage& db, const std::vector<std::string>& args);
Response ExecuteGeopos(DataStorage& db, const std::vector<std::string>& args);
Response ExecuteGeodist(DataStorage& db, const std::vector<std::string>& args);
Response ExecuteGeosearch(DataStorage& db, const std::vector<std::string>& args);
Response ExecuteGeosearchstore(DataStorage& db, const std::vector<std::string>& args);


