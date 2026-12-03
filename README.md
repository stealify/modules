# `stealify/modules` — Native C/C++ OS, V8 & Network Standard Library

Canonical source-only catalog of **32 native Stealify C/C++ modules** (indexed in [`modules.ldjson`](modules.ldjson), zero binary/cache bloat) powering the Stealify runtime stack across Windows, Linux, and macOS:

- **Platform & Event Loops (`10`):** `platform`, `platform-windows`, `platform-windows-iocp`, `platform-linux`, `platform-linux-epoll`, `platform-mac`, `platform-mac-kqueue`, `poller`, `loop`, `scheduler`
- **V8 & Runtime (`9`):** `v8`, `v8-binding`, `v8-monolith`, `v8-snapshot`, `snapshot`, `lo-main`, `stealify`, `repl`, `load-node-addon`
- **FS, Process & ABI (`5`):** `core`, `fs`, `fsmount`, `proc`, `system`
- **Networking & Domain Stack (`8`):** `dns`, `dns-server`, `udp`, `net`, `netlink`, `tuntap`, `wireguard`, `pico`

## Stealify Stack Architecture

| Repo | Role |
| :--- | :--- |
| `stealify/stealify` | Core runtime (`b8g-stealify-abi.h`, `globalThis.host`, native C++20 `stealify.exe` CLI) |
| `stealify/lang` | Authoring language (`stealifyModule`, `defineBuild`, `runMain`, `c-template`, `BlastTriplet`) |
| `stealify/modules` | Native C/C++ platform, V8, FS, poller, WireGuard, and DNS libraries |
| `stealify/b8g` | Build engine (`b8g-cc` CAS, `damped-gravity-dirty-wave-spinwave-bus`, `target:web` COOP/COEP SW) |
| `stealify/node` | ABI-stable N-API bridge & `module.registerHooks()` resolver for Node.js 18–27+ |
