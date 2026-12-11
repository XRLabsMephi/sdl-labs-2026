#include <wolf/render/SdlPresenter.hpp>

#include <wolf/render/FrameBuffer.hpp>

#include <SDL3/SDL.h>

namespace wolf
{
SdlPresenter::SdlPresenter(SDL_Renderer* renderer, int width, int height) : renderer_(renderer)
{
    texture_ = SDL_CreateTexture(renderer_, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STREAMING, width, height);
}

SdlPresenter::~SdlPresenter()
{
    if (texture_)
    {
        SDL_DestroyTexture(texture_);
    }
}

bool SdlPresenter::valid() const
{
    return renderer_ && texture_;
}

void SdlPresenter::present(const FrameBuffer& frameBuffer)
{
    SDL_UpdateTexture(texture_, nullptr, frameBuffer.data(), frameBuffer.width() * static_cast<int>(sizeof(Pixel)));
    SDL_RenderClear(renderer_);
    SDL_RenderTexture(renderer_, texture_, nullptr, nullptr);
    SDL_RenderPresent(renderer_);
}
}
