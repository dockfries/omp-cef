#pragma once

#include "samp/components/chat_view.hpp"

#include <sampapi/0.3.7-R2/CChat.h>

class ChatView_R2 : public IChatView
{
public:
    ChatView_R2() = default;
    ~ChatView_R2() override = default;

    void Clear() override;

private:
    sampapi::v037r2::CChat* GetChat() const;
};
