#include "game.hpp"

#include <samp/addresses.hpp>

GameView_R2::GameView_R2()
{
    auto* base = SampAddresses::Instance().Base();

    c_game_ptr_ = *reinterpret_cast<void**>(base + 0x21A114);
    set_cursor_fn_ = base + 0x9BDD0;
    process_input_enable_fn_ = base + 0x9BCB0;
}

void GameView_R2::SetCursorMode(int mode, bool hideCursorImmediately)
{
    if (!set_cursor_fn_ || !c_game_ptr_)
        return;

    using Fn = void(__thiscall*)(void*, int, int);
    auto func = reinterpret_cast<Fn>(set_cursor_fn_);
    func(c_game_ptr_, mode, hideCursorImmediately);
}

void GameView_R2::ProcessInputEnabling()
{
    if (!process_input_enable_fn_ || !c_game_ptr_)
        return;

    using Fn = void(__thiscall*)(void*);
    auto func = reinterpret_cast<Fn>(process_input_enable_fn_);
    func(c_game_ptr_);
}