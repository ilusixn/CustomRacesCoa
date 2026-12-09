#include "CoA/Source/Modules/Housing/HousingHost.h"
#include "CoA/Source/Runtime/CVars.h"
#include "CoA/Source/Runtime/Events.h"
#include "CoA/Source/Runtime/Log.h"
#include "CoA/Source/Runtime/LuaReg.h"
#include "CoA/Source/Runtime/Packet.h"
#include "WoW/Source/WowSvcs/WowSvcsClient/ClientServices.h"
#include <cstdarg>
#include <cstdio>
#include <deque>
#include <string>
#include <vector>

void AddHousingExtension();

namespace {
std::vector<RenderScript*> s_render;
std::vector<WorldScript*> s_world;
std::vector<ClientScript*> s_client;
std::vector<NetScript*> s_net;
std::vector<CoA::Binding> s_natives;
std::deque<std::string> s_names;   // stable storage for the names the queues keep pointers to
struct Handler { uint32_t opcode; ExtensionMessageHandler fn; void* param; };
std::vector<Handler> s_handlers;
std::deque<CVar*> s_cvarSlots;
std::deque<CoA::CVarEntry> s_cvarEntries;

const char* Keep(const char* text) { s_names.emplace_back(text ? text : ""); return s_names.back().c_str(); }
}

RenderScript::RenderScript(const char*) { s_render.push_back(this); }
WorldScript::WorldScript(const char*) { s_world.push_back(this); }
ClientScript::ClientScript(const char*) { s_client.push_back(this); }
NetScript::NetScript(const char*) { s_net.push_back(this); }

void HousingHost::Log(const char* format, ...) {
    char line[1024];
    va_list args;
    va_start(args, format);
    std::vsnprintf(line, sizeof(line), format, args);
    va_end(args);
    CoA::Log::Printf("%s", line);
}

CVar* HousingHost::RegisterCVar(const char* name, const char* help, uint32_t flags, const char* value, ExtensionCVarCallback callback,
    uint32_t category) {
    // The world queue registers it with the world CVars (and again after each logout); the slot always holds it.
    s_cvarSlots.push_back(nullptr);
    s_cvarEntries.push_back(CoA::CVarEntry{ Keep(name), Keep(help), flags, Keep(value), callback, category, false, &s_cvarSlots.back() });
    CoA::CVars::Queue(s_cvarEntries.back(), true);
    return nullptr;
}

void HousingHost::RegisterMessageHandler(uint32_t opcode, ExtensionMessageHandler handler, void* param) {
    s_handlers.push_back({ opcode, handler, param });
}

bool HousingHost::SendClientMessage(uint32_t opcode, const void* payload, uint32_t bytes) {
    CoA::Packet packet(opcode);
    if (bytes) packet.Data(payload, bytes);
    packet.Send();
    return true;
}

void HousingHost::RegisterLuaFunction(const char* name, int (*fn)(lua_State*), uint32_t) {
    s_natives.push_back(CoA::Binding{ "", Keep(name), fn });
}

void HousingHost::RegisterFrameScriptEvent(const char* name, uint32_t) { CoA::Events::Queue(Keep(name)); }

uint32_t HousingHost::GetFrameScriptEventIndex(const char* name) {
    const int32_t id = CoA::Events::Id(name);
    return id < 0 ? UINT32_MAX : static_cast<uint32_t>(id);
}

namespace CoA::Housing {
CVar* EnabledSlot() { return s_cvarSlots.empty() ? nullptr : s_cvarSlots.front(); }

void Init() {
    AddHousingExtension();
    CoA::LuaReg::AddModule(s_natives.data(), s_natives.size());
}

void NetInit() {
    for (const Handler& h : s_handlers) ClientServices::SetMessageHandler(static_cast<NETMESSAGE>(h.opcode), h.fn, h.param);
}

void MapLoaded(uint32_t mapId) {
    for (WorldScript* s : s_world) s->OnMapUnload();
    for (WorldScript* s : s_world) s->OnMapLoaded(mapId, "");
}

void Update(float elapsedSec) { for (ClientScript* s : s_client) s->OnUpdate(elapsedSec); }

void WorldRendered() { for (RenderScript* s : s_render) s->OnWorldRendered(); }

void LeaveWorld() {
    for (ClientScript* s : s_client) s->OnLeaveWorld();
    for (WorldScript* s : s_world) s->OnLogoutComplete();
}
}
