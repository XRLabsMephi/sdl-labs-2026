#pragma once

struct SDL_Renderer;
struct SDL_Texture;

namespace wolf
{
class FrameBuffer;

class SdlPresenter
{
public:
    SdlPresenter(SDL_Renderer* renderer, int width, int height);
    ~SdlPresenter();

    SdlPresenter(const SdlPresenter&) = delete;
    SdlPresenter& operator=(const SdlPresenter&) = delete;

    bool valid() const;
    void present(const FrameBuffer& frameBuffer);

private:
    SDL_Renderer* renderer_ = nullptr;
    SDL_Texture* texture_ = nullptr;
};
}
