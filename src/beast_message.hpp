/**
 * This is the class for SBS messages
 */

#ifndef BEAST_MESSAGE_HPP
#define BEAST_MESSAGE_HPP

#include <string>
#include <vector>

namespace beast {
    enum class BeastType {
        INFO,
        WARNING,
        ERROR
    };

    class BeastMessage {
        private:
            std::string orig_text; // Message text
            BeastType type; // Type of message (info, warning, error)
            std::vector<std::string> messageFields;

        public:
            BeastMessage(const std::string text, BeastType type);

            BeastType getType() const { return type; }
            const std::string &getText() const { return orig_text; }
            bool isValid() const;
            void printSplitMessage() const;
            std::string getMessageICAO() const;
            bool getIsOnGround() const;
    };
}


#endif //BEAST_MESSAGE_HPP
