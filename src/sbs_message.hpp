/**
 * This is the class for SBS messages
 */

#ifndef SBS_MESSAGE_HPP
#define SBS_MESSAGE_HPP

#include <string>
#include <vector>

namespace sbs {
    enum class SbsType {
        INFO,
        WARNING,
        ERROR
    };

    class SbsMessage {
        private:
            std::string orig_text; // Message text
            SbsType type; // Type of message (info, warning, error)
            std::vector<std::string> messageFields;

        public:
            SbsMessage(const std::string text, SbsType type);

            SbsType getType() const { return type; }
            const std::string &getText() const { return orig_text; }
            bool isValid() const;
            void printSplitMessage() const;
            std::string getMessageICAO() const;
            bool getIsOnGround() const;
    };
}


#endif //SBS_MESSAGE_HPP
