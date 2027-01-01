#pragma once

#include "samp/components/chat_view.hpp"

#include <sampapi/0.3.7-R4/CChat.h>

class ChatView_R4 : public IChatView
{
public:
    ChatView_R4() = default;
    ~ChatView_R4() override = default;

    void Clear() override;

private:
    sampapi::v037r4::CChat* GetChat() const;
};
