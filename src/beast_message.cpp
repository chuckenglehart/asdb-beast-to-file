/**
 * This is the class for SBS messages
 */

#include <algorithm>
#include <iostream>
#include <sstream>
#include "beast_message.hpp"

template <class InIt, class OutIt>
void Split(InIt begin, InIt end, OutIt splits)
{
    InIt current = begin;
    while (begin != end)
    {
        if (*begin == ',')
        {
            *splits++ = std::string(current,begin);
            current = ++begin;
        }
        else
            ++begin;
    }
    *splits++ = std::string(current,begin);
}


beast::BeastMessage::BeastMessage( const std::string text , BeastType type) : orig_text{text}, type{BeastType::INFO}
{
    if( text.empty()) {
        this->type = BeastType::WARNING;
        this->orig_text = "Empty message";
        return;
    }
    this->orig_text = text;
    this->type = type;
    std::stringstream ss(this->orig_text);
    std::string item;

    while(std::getline(ss, item))
    {
        Split(item.begin(), item.end(), std::back_inserter(this->messageFields));
    }
}

bool beast::BeastMessage::isValid() const
{
    if (this->messageFields.size() < 22) {
        return false;
    }
    return true;
}

void beast::BeastMessage::printSplitMessage() const
{
    if (!this->isValid()) {
        return;
    }
    std::for_each(this->messageFields.begin(), this->messageFields.end(), [](const std::string& value)
    {
        std::cout << value << std::endl;
    });
}   

std::string beast::BeastMessage::getMessageICAO() const
{

    if (!this->isValid()) {
            return "N/A";
    }
    return this->messageFields[4];
}

bool beast::BeastMessage::getIsOnGround() const
{
    if (!this->isValid()) {
            return "N/A";
    }
    return (this->messageFields[21] != "0");
}   