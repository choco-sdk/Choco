#pragma once
#include <cstdint>
#include <functional>
#include <string>
#include <string_view>
#include <typeindex>
#include <unordered_map>
#include <vector>
namespace choco_sdk {
inline constexpr std::uint32_t api_version = 1;
inline constexpr std::string_view loader_version = "0.1.0";
enum class LogLevel : std::uint8_t { debug, info, warning, error };
using LogSink = std::function<void(LogLevel, std::string_view)>;
void set_log_sink(LogSink sink);
void log(LogLevel level, std::string_view message);
struct ModMetadata {
 std::string id, name, version, description;
 std::uint32_t required_api{api_version};
};
enum class RegistryStatus { added, invalid_metadata, duplicate_id, incompatible_api };
class ModRegistry {
public:
 RegistryStatus add(ModMetadata metadata);
 [[nodiscard]] const ModMetadata* find(std::string_view id) const;
 [[nodiscard]] const std::vector<ModMetadata>& entries() const noexcept;
 void clear();
private:
 std::vector<ModMetadata> entries_;
};
class EventBus {
public:
 using Subscription = std::uint64_t;
 template<class Event> Subscription subscribe(std::function<void(const Event&)> callback) {
  const auto token = next_token_++;
  listeners_[std::type_index(typeid(Event))].push_back(Listener{token, [fn = std::move(callback)](const void* event) { fn(*static_cast<const Event*>(event)); }});
  return token;
 }
 bool unsubscribe(Subscription token);
 template<class Event> void publish(const Event& event) const {
  const auto found = listeners_.find(std::type_index(typeid(Event)));
  if (found == listeners_.end()) return;
  for (const auto& listener : found->second) listener.invoke(&event);
 }
 void clear();
private:
 struct Listener { Subscription token; std::function<void(const void*)> invoke; };
 Subscription next_token_{1};
 std::unordered_map<std::type_index, std::vector<Listener>> listeners_;
};
struct CoreInfo { std::string version{loader_version}; std::uint32_t api{api_version}; };
CoreInfo core_info();
} // namespace choco_sdk
