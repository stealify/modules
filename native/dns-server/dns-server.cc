/**
 * @file packages/@awesome-os/b8g/lib/dns-server/dns-server.cc
 * @description Native b8g-abi component for DNS Server & In-Memory Synchronous Resolver.
 *
 * Implements the universal b8g-abi binary contract (COMPONENT_MODULE) without
 * engine-specific V8 dependencies, enabling execution across b8g, Node.js, and WASM runtimes.
 */

#include <string>
#include <unordered_map>
#include <cstring>
#include "binding.h"

static const component_api_t* g_component = nullptr;

static std::unordered_map<std::string, std::string> dns_records = {
    {"example.com", "192.0.2.1"},
    {"localhost", "127.0.0.1"}
};

// Direct synchronous lookup matching b8g-abi calling convention
static void resolveSyncSlow(component_args_t* args) {
  if (g_component->args_length(args) < 1) {
    g_component->throw_error(args, "Domain string argument required");
    return;
  }

  size_t len = 0;
  const char* str = g_component->arg_string(args, 0, &len);
  if (!str) {
    g_component->throw_error(args, "Domain string argument required");
    return;
  }

  std::string domain(str, len);
  // Strip trailing dot if present
  if (!domain.empty() && domain.back() == '.') {
    domain.pop_back();
  }

  std::string ip = "NXDOMAIN";
  auto it = dns_records.find(domain);
  if (it != dns_records.end()) {
    ip = it->second;
  } else {
    // Check wildcard (*.domain)
    for (const auto& kv : dns_records) {
      if (kv.first.rfind("*.", 0) == 0) {
        std::string suffix = kv.first.substr(1); // includes dot, e.g. ".example.com"
        if (domain.length() >= suffix.length() &&
            domain.compare(domain.length() - suffix.length(), suffix.length(), suffix) == 0) {
          ip = kv.second;
          break;
        }
      }
    }
  }

  g_component->return_string(args, ip.data(), ip.length());
}

// Add or update an in-memory DNS record
static void addRecordSlow(component_args_t* args) {
  if (g_component->args_length(args) < 2) {
    g_component->throw_error(args, "Domain and IP string arguments required");
    return;
  }

  size_t d_len = 0;
  size_t ip_len = 0;
  const char* d_str = g_component->arg_string(args, 0, &d_len);
  const char* ip_str = g_component->arg_string(args, 1, &ip_len);

  if (!d_str || !ip_str) {
    g_component->throw_error(args, "Domain and IP string arguments required");
    return;
  }

  std::string domain(d_str, d_len);
  if (!domain.empty() && domain.back() == '.') {
    domain.pop_back();
  }

  dns_records[domain] = std::string(ip_str, ip_len);
  g_component->return_void(args);
}

// Remove record from map
static void removeRecordSlow(component_args_t* args) {
  if (g_component->args_length(args) < 1) {
    g_component->throw_error(args, "Domain string argument required");
    return;
  }

  size_t len = 0;
  const char* str = g_component->arg_string(args, 0, &len);
  if (!str) {
    g_component->throw_error(args, "Domain string argument required");
    return;
  }

  std::string domain(str, len);
  if (!domain.empty() && domain.back() == '.') {
    domain.pop_back();
  }

  bool erased = dns_records.erase(domain) > 0;
  g_component->return_bool(args, erased);
}

// Clear all records from map
static void clearRecordsSlow(component_args_t* args) {
  dns_records.clear();
  g_component->return_void(args);
}

// b8g-abi component module initialization
static int init_dns_server(component_env_t* env, component_module_t* target, const component_api_t* component) {
  g_component = component;
  component_module_t* mod = component->create_module(env, "dns_server");

  component->set_method(mod, "resolveSync", resolveSyncSlow);
  component->set_method(mod, "addRecord", addRecordSlow);
  component->set_method(mod, "removeRecord", removeRecordSlow);
  component->set_method(mod, "clearRecords", clearRecordsSlow);

  component->set_submodule(target, "dns_server", mod);
  return 0;
}

// Universal b8g-abi module export
COMPONENT_MODULE(dns_server, init_dns_server)
