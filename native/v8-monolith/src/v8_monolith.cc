// [Auto-generated bindings by awesome-os-component]










#if __has_include("b8g_abi.h")
#include "b8g_abi.h"
#elif __has_include("b8g-abi/b8g_abi.h")
#include "b8g-abi/b8g_abi.h"
#else
#include "binding.h"
#endif

static const component_api_t* g_component = nullptr;


#ifdef __linux__

#endif
#ifdef __MACH__

#endif
#ifdef _WIN64

#endif


#ifdef __linux__

#endif
#ifdef __MACH__

#endif
#ifdef _WIN64

#endif


static int init_v8_monolith(component_env_t* env, component_module_t* target, const component_api_t* component) {
  g_component = component;
  component_module_t* mod = component->create_module(env, "v8_monolith");

#ifdef __linux__

#endif
#ifdef __MACH__

#endif
#ifdef _WIN64

#endif

#ifdef __linux__

#endif
#ifdef __MACH__

#endif
#ifdef _WIN64

#endif



#ifdef __MACH__

#endif
#ifdef __linux__

#endif
#ifdef _WIN64

#endif
  component->set_submodule(target, "v8_monolith", mod);

  return 0;
}

COMPONENT_MODULE(v8_monolith, init_v8_monolith)


