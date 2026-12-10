#ifndef COA_SOURCE_MODULES_HOUSING_HOUSINGHOST_H
#define COA_SOURCE_MODULES_HOUSING_HOUSINGHOST_H

// The few services of Esteria's ExtensionMgr that its Housing extension uses, on CoA's module runtime.
// Script objects register themselves; the client calls the Run* seams (docs/2026-12-09-housing.md).
#include "Engine/Source/ConsoleBase/ConsoleVar.h"
#include "Engine/Source/ConsoleBase/Types.h"
#include "WoW/Source/Net/Types.h"
#include <cstdint>

class CDataStore;
class NetClient;
struct lua_State;

constexpr uint32_t FRAMESCRIPT_CONTEXTS_GAME = 1;
using ExtensionCVarCallback = bool (*)(CVar*, const char*, const char*, void*);
using ExtensionMessageHandler = int32_t (*)(void* param, NETMESSAGE msgId, uint32_t time, CDataStore* msg);

class HousingHost {
public:
    static void Log(const char* format, ...);
    static CVar* RegisterCVar(const char* name, const char* help, uint32_t flags, const char* value, ExtensionCVarCallback callback,
        uint32_t category);
    static void RegisterMessageHandler(uint32_t opcode, ExtensionMessageHandler handler, void* param);
    static bool SendClientMessage(uint32_t opcode, const void* payload, uint32_t bytes);
    static void RegisterLuaFunction(const char* name, int (*fn)(lua_State*), uint32_t contexts);
    static void RegisterFrameScriptEvent(const char* name, uint32_t contexts);
    static uint32_t GetFrameScriptEventIndex(const char* name);
};

class RenderScript {
public:
    explicit RenderScript(const char*);
    virtual ~RenderScript() = default;
    virtual void OnWorldRendered() {}
};

class WorldScript {
public:
    explicit WorldScript(const char*);
    virtual ~WorldScript() = default;
    virtual void OnMapLoaded(uint32_t, const char*) {}
    virtual void OnMapUnload() {}
    virtual void OnLogoutComplete() {}
};

class ClientScript {
public:
    explicit ClientScript(const char*);
    virtual ~ClientScript() = default;
    virtual void OnUpdate(float) {}
    virtual void OnLeaveWorld() {}
};

class NetScript {
public:
    explicit NetScript(const char*);
    virtual ~NetScript() = default;
    virtual void OnDisconnected(NetClient&) {}
};

namespace CoA::Housing {
    CVar* EnabledSlot();              // housingEnabled once the world CVars are registered
    void Init();             // module list: CVar, events and Lua natives queue before the client creates them
    void NetInit();          // Client.cpp: message handlers, beside the other world opcodes
    void MapLoaded(uint32_t mapId);   // SMSG_NEW_WORLD / SMSG_LOGIN_VERIFY_WORLD
    void Update(float elapsedSec);    // CGWorldFrame::OnWorldUpdate
    void WorldRendered();             // CGWorldFrame::OnWorldRender, before the screen effects
    void LeaveWorld();                // CGPlayer_C::DestructActivePlayer
    float EditorCameraDistance();     // Camera.cpp: the zoom limit while building outdoors, 0 for the game's own
}

#endif
