#include <choco_sdk/api.hpp>
#include <algorithm>
#include <cstdio>
#include <mutex>
#include <string>
#if defined(CHOCO_ANDROID)
#include <android/log.h>
#endif
namespace choco_sdk { namespace {
std::mutex sink_mutex;
LogSink active_sink;
void default_sink(LogLevel level, std::string_view message) {
#if defined(CHOCO_ANDROID)
 int priority = ANDROID_LOG_INFO;
 switch(level) { case LogLevel::debug: priority=ANDROID_LOG_DEBUG; break; case LogLevel::info: priority=ANDROID_LOG_INFO; break; case LogLevel::warning: priority=ANDROID_LOG_WARN; break; case LogLevel::error: priority=ANDROID_LOG_ERROR; break; }
 __android_log_write(priority, "Choco", std::string(message).c_str());
#else
 const char* prefix="INFO";
 switch(level) { case LogLevel::debug: prefix="DEBUG"; break; case LogLevel::info: prefix="INFO"; break; case LogLevel::warning: prefix="WARN"; break; case LogLevel::error: prefix="ERROR"; break; }
 std::fprintf(stderr, "[Choco/%s] %.*s\n", prefix, static_cast<int>(message.size()), message.data());
#endif
}
bool valid_id(std::string_view id) {
 if(id.empty() || id.size()>96) return false; return std::all_of(id.begin(), id.end(), [](unsigned char c) { return (c>='a'&&c<='z')||(c>='0'&&c<='9')||c=='.'||c=='_'||c=='-'; });
}}
void set_log_sink(LogSink sink) { std::lock_guard lock(sink_mutex); active_sink=std::move(sink); }
void log(LogLevel level, std::string_view message) { LogSink sink; {std::lock_guard lock(sink_mutex); sink=active_sink;} if(sink) sink(level,message); else default_sink(level,message); }
RegistryStatus ModRegistry::add(ModMetadata metadata) {
 if(!valid_id(metadata.id)||metadata.name.empty()||metadata.version.empty()) return RegistryStatus::invalid_metadata;
 if(metadata.required_api!=api_version) return RegistryStatus::incompatible_api;
 if(find(metadata.id)) return RegistryStatus::duplicate_id;
 entries_.push_back(std::move(metadata)); return RegistryStatus::added;
}
const ModMetadata* ModRegistry::find(std::string_view id) const { auto it=std::find_if(entries_.begin(),entries_.end(),[&](const auto& m){return m.id==id;}); return it==entries_.end()?nullptr:&*it; }
const std::vector<ModMetadata>& ModRegistry::entries() const noexcept {return entries_;}
void ModRegistry::clear(){entries_.clear();}
bool EventBus::unsubscribe(Subscription token) { for(auto& [type,listeners]:listeners_){(void)type; auto before=listeners.size(); std::erase_if(listeners,[token](const Listener& l){return l.token==token;}); if(before!=listeners.size()) return true;} return false; }
void EventBus::clear(){listeners_.clear();}
CoreInfo core_info(){return {};}
} // namespace choco_sdk
