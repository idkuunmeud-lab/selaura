#include "runtime.hpp"

#include <spdlog/spdlog.h>

#include "hooks/hooks.hpp"

namespace Selaura {
    Runtime::Runtime(const RuntimeContext& ctx) {
        spdlog::info("[Selaura Runtime] Created runtime.");
        spdlog::info("[Selaura Runtime] Running on Minecraft Version: {}.{}.{}.{}",
            ctx.mVersionMajor,
            ctx.mVersionMinor,
            ctx.mVersionBuild,
            ctx.mVersionRevision);

        this->mThreadId = ctx.mThreadId;

        this->mClientCtx = std::make_unique<ClientContext>();
        this->mServerCtx = std::make_unique<ServerContext>();
        this->mEventManager = std::make_unique<EventManager>();
    }

    void Runtime::start(){
        Selaura::InitHooks();
    }
};
