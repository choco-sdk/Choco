#include <choco_sdk/api.hpp>
#include <cassert>
int main(){
 using namespace choco_sdk;
 ModRegistry r;
 assert(r.add({"test.mod","Test","1.0.0","",api_version})==RegistryStatus::added);
 assert(r.add({"test.mod","Duplicate","1.0.0","",api_version})==RegistryStatus::duplicate_id);
 assert(r.add({"Bad ID","Bad","1.0.0","",api_version})==RegistryStatus::invalid_metadata);
 assert(r.add({"test.other","Other","1.0.0","",99})==RegistryStatus::incompatible_api);
 assert(r.entries().size()==1 && r.find("test.mod") && !r.find("missing"));
 struct Tick{int frame;}; EventBus bus; int seen=0;
 auto token=bus.subscribe<Tick>([&](const Tick& e){seen=e.frame;});
 bus.publish(Tick{12}); assert(seen==12); assert(bus.unsubscribe(token)); bus.publish(Tick{42}); assert(seen==12); assert(!bus.unsubscribe(token));
 bool captured=false; set_log_sink([&](LogLevel l,std::string_view m){captured=l==LogLevel::warning&&m=="test log";}); log(LogLevel::warning,"test log"); assert(captured); set_log_sink({});
 assert(core_info().api==api_version); return 0;
}
