#define SDL_MAIN_USE_CALLBACKS
#include <cmath>
#include <memory>
#include <source_location>
#include <span>
#include <vector>
#include <SDL3/SDL_main.h>
#include "SDL3/SDL_log.h"
#include "SDL3/SDL_render.h"
#include <blend2d/blend2d.h>

#include "SDL3/SDL_assert.h"
#include "SDL3/SDL_hints.h"

auto chk(bool result, const std::source_location &loc = {}) -> void {
    if (!result) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "%s:%d:%d (%s): %s", loc.file_name(), loc.line(), loc.column(),
                     loc.function_name(), SDL_GetError());
        std::exit(1);
    }
}

class App {
public:
    App() = default;

    auto Init(std::span<char *> args) -> SDL_AppResult {
        chk(SDL_SetHint("SDL_MAIN_CALLBACK_RATE", "60"));
        chk(SDL_Init(SDL_INIT_VIDEO));
        window_ = SDL_CreateWindow("Codotaku", 800, 600, SDL_WINDOW_RESIZABLE);
        chk(window_);
        UpdateSurface();

        return SDL_APP_CONTINUE;
    }

    auto Iterate() -> SDL_AppResult {
        Render();
        return SDL_APP_CONTINUE;
    }

    auto Event(const SDL_Event *event) -> SDL_AppResult {
        switch (event->type) {
            case SDL_EVENT_QUIT:
                return SDL_APP_SUCCESS;
            case SDL_EVENT_WINDOW_RESIZED:
                UpdateSurface();
                return SDL_APP_CONTINUE;
            default:
                return SDL_APP_CONTINUE;
        }
    }

    auto Quit(SDL_AppResult result) -> void {
        image_.reset();
        SDL_DestroyWindowSurface(window_);
        SDL_DestroyWindow(window_);
        SDL_Quit();
    }

private:
    SDL_Window *window_;
    SDL_Surface *surface_;
    BLImage image_;

    auto UpdateSurface() -> void {
        surface_ = SDL_GetWindowSurface(window_);
        chk(surface_);

        const BLResult res = image_.create_from_data(surface_->w, surface_->h, BL_FORMAT_PRGB32, surface_->pixels,
                                                     surface_->pitch);
        SDL_assert_release(res == BL_SUCCESS);
    }

    auto Render() -> void {
        BLContext ctx(image_);
        ctx.clear_all();
        ctx.set_fill_style(BLRgba32(0xFF1A1A2E));
        ctx.fill_all();
        ctx.end();
        chk(SDL_UpdateWindowSurface(window_));
    }
};

auto SDL_AppInit(void **appstate, int argc, char **argv) -> SDL_AppResult {
    auto app = std::make_unique<App>();
    const auto result = app->Init(std::span(argv, argc));
    *appstate = app.release();
    return result;
}

auto SDL_AppIterate(void *appstate) -> SDL_AppResult {
    const auto app = static_cast<App *>(appstate);
    return app->Iterate();
}

auto SDL_AppEvent(void *appstate, SDL_Event *event) -> SDL_AppResult {
    const auto app = static_cast<App *>(appstate);
    return app->Event(event);
}

auto SDL_AppQuit(void *appstate, SDL_AppResult result) -> void {
    const std::unique_ptr<App> app(static_cast<App *>(appstate));
    app->Quit(result);
}

