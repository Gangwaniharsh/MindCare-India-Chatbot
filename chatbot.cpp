#include <iostream>
#include <string>
#include <map>
#include <memory>
#include <sstream>
#include <algorithm>
#include <cctype>

using namespace std;


string escapeJSON(const string& input) {
    string output;
    for (char c : input) {
        switch (c) {
            case '"':
                output += "\\\"";
                break;
            case '\\':
                output += "\\\\";
                break;
            case '\n':
                output += "\\n";
                break;
            case '\r':
                output += "\\r";
                break;
            case '\t':
                output += "\\t";
                break;
            case '\b':
                output += "\\b";
                break;
            case '\f':
                output += "\\f";
                break;
            default:
                output += c;
        }
    }
    return output;
}

string urlDecode(const string& encoded) {
    string decoded;
    for (size_t i = 0; i < encoded.length(); ++i) {
        if (encoded[i] == '%') {
            if (i + 2 < encoded.length()) {
                string hex = encoded.substr(i + 1, 2);
                char decodedChar = static_cast<char>(strtol(hex.c_str(), nullptr, 16));
                decoded += decodedChar;
                i += 2;
            }
        } else if (encoded[i] == '+') {
            decoded += ' ';
        } else {
            decoded += encoded[i];
        }
    }
    return decoded;
}


string getQueryParam(const string& queryString, const string& paramName) {
    string searchParam = paramName + "=";
    size_t pos = queryString.find(searchParam);
    
    if (pos == string::npos) {
        return "";
    }
    
    size_t valueStart = pos + searchParam.length();
    size_t valueEnd = queryString.find("&", valueStart);
    
    if (valueEnd == string::npos) {
        valueEnd = queryString.length();
    }
    
    string encodedValue = queryString.substr(valueStart, valueEnd - valueStart);
    return urlDecode(encodedValue);
}



class MindCareBot {
private:
    
    struct Menu {
        string message;
        map<string, string> options; 
    };

    map<string, Menu> menus;
    map<string, string> responses;

    void initializeMenus() {
   
        menus["main"].message = "👋 Hi there! Welcome to your mental wellness space. I'm here to support you on your journey to better mental health.";
        menus["main"].options = {
            {"😰 I'm stressed", "stressed"},
            {"😊 Mood check-in", "mood"},
            {"🫁 Breathing exercises", "breathing"},
            {"💆 Self-care tips", "selfcare"},
            {"📚 Learn & Grow", "stress_management"},
            {"💝 Inspiration", "quotes"},
            {"🆘 Crisis help", "resources"},
            {"👨‍⚕️ Professional help", "therapy"}
        };

        menus["mood"].message = "How are you feeling right now? Be honest with yourself.";
        menus["mood"].options = {
            {"🎉 Great!", "mood_good"},
            {"😐 Neutral", "mood_okay"},
            {"😔 Not well", "mood_bad"},
            {"⬅️ Back", "main"}
        };

        menus["stressed"].message = "I understand. Stress can feel overwhelming. Let's work through this together. What would help you the most right now?";
        menus["stressed"].options = {
            {"🫁 Breathing exercise", "breathing"},
            {"😌 Relaxation", "relaxation"},
            {"💡 Stress tips", "stress_tips"},
            {"⬅️ Back", "main"}
        };

        menus["breathing"].message = "Let's calm your mind and body with a breathing exercise. Choose a technique that feels right for you.";
        menus["breathing"].options = {
            {"4-7-8 Breathing", "breathing_478"},
            {"Box Breathing", "breathing_box"},
            {"Deep Breathing", "breathing_deep"},
            {"⬅️ Back", "main"}
        };

        
        menus["selfcare"].message = "Self-care is essential for your wellbeing. What area would you like to focus on?";
        menus["selfcare"].options = {
            {"🏃 Physical care", "physical_care"},
            {"💭 Emotional care", "emotional_care"},
            {"👥 Social care", "social_care"},
            {"⬅️ Back", "main"}
        };

     
        menus["stress_management"].message = "There are many ways to manage stress. What's on your mind?";
        menus["stress_management"].options = {
            {"💼 Work stress", "work_stress"},
            {"❤️ Relationships", "relationship_stress"},
            {"💰 Financial worry", "financial_stress"},
            {"⏰ Time management", "time_management"},
            {"🎯 Focus & flow", "focus_techniques"},
            {"🎪 Goal setting", "goal_setting"},
            {"⬅️ Back", "main"}
        };

     
        menus["resources"].message = "If you're in crisis, these resources are here for you. You are not alone.";
        menus["resources"].options = {
            {"📞 Hotline numbers", "hotlines"},
            {"📱 Mental health apps", "apps"},
            {"⬅️ Back", "main"}
        };

        // Therapy Menu
        menus["therapy"].message = "Professional support can be transformative. Let's explore your options.";
        menus["therapy"].options = {
            {"📖 Types of therapy", "therapy_types"},
            {"🔍 Find a therapist", "finding_therapist"},
            {"💻 Online therapy", "online_therapy"},
            {"⬅️ Back", "main"}
        };
    }

    void initializeResponses() {
        responses["stressed"] = "I hear you. Stress is real, and it's okay to feel overwhelmed. Remember, you're not alone in this. Let's find some relief together. 💙";
        
        responses["relaxation"] = "Here's a powerful technique: Close your eyes and tense every muscle in your body for 5 seconds, then release everything at once and let your body relax for 15 seconds. Feel the difference? That's the power of your mind. 🌟";
        
        responses["stress_tips"] = "Here are proven stress management strategies:\\n\\n✓ Practice deep, intentional breathing\\n✓ Take short breaks (5-10 mins) every hour\\n✓ Move your body regularly - even a short walk helps\\n✓ Protect your sleep - it's when your mind heals\\n✓ Share your feelings with someone you trust";
        
        responses["breathing_478"] = "4-7-8 Breathing Technique:\\n\\nBreathe in for 4 seconds, hold for 7 seconds, exhale for 8 seconds.\\nRepeat 4 times. You're doing great! 💫";
        
        responses["breathing_box"] = "Box Breathing Technique:\\n\\nBreathe in for 4, hold for 4, exhale for 4, hold for 4.\\nRepeat 4-5 times. Feel the rhythm. 🫁";
        
        responses["breathing_deep"] = "Deep Breathing Technique:\\n\\nSlow breath in through your nose (5 seconds), out through your mouth (5 seconds).\\nRepeat 5 times. Calm your nervous system. ✨";
        
        responses["quotes"] = "Here's something to inspire you:\\n\\n💭 \\\"The only way out is through.\\\" - Robert Frost\\n\\nEvery challenge you face makes you stronger. Keep going! 🌟";
        
        responses["hotlines"] = "Crisis Resources:\\n\\n🆘 988 - Suicide & Crisis Lifeline (US)\\n💬 Text HOME to 741741\\n📞 SAMHSA Helpline: 1-800-662-4357\\n🌍 findahelpline.com";
        
        responses["apps"] = "Apps that can support your mental health journey:\\n\\n📱 Calm - Meditation & sleep\\n📱 Headspace - Mindfulness made easy\\n📱 Talkspace - Online therapy\\n📱 Moodfit - Mood tracking\\n📱 Woebot - AI mental health support";
        
        responses["mood_good"] = "That's wonderful! 🎉 Celebrate this feeling. When you're doing well, it's the perfect time to build good habits that support your wellbeing. You've got this! 💪";
        
        responses["mood_okay"] = "It's completely normal to have neutral days. 😊 These moments are opportunities for small acts of self-care. What's one thing that could lift your mood today?";
        
        responses["mood_bad"] = "I'm sorry you're struggling right now. 💙 Please know that difficult emotions are temporary and valid. Would you like to try a calming exercise or connect with resources? You deserve support.";
        
        responses["physical_care"] = "Physical self-care is the foundation of wellbeing:\\n\\n🚶 Take a walk in nature - even 10 minutes\\n🍎 Nourish your body with healthy food\\n🧘 Gentle stretching or yoga\\n😴 Aim for 7-9 hours of quality sleep\\n💧 Stay hydrated throughout the day";
        
        responses["emotional_care"] = "Nurture your inner world:\\n\\n📔 Journal - write freely without judgment\\n🧘 Meditate - even 5 minutes helps\\n🎵 Listen to music that moves you\\n💭 Practice self-compassion and acceptance\\n📚 Read something uplifting";
        
        responses["social_care"] = "Connection is healing:\\n\\n👥 Reach out to someone you care about\\n🎯 Join groups with shared interests\\n💬 Have meaningful conversations\\n🚪 Set healthy boundaries lovingly\\n👂 Listen with your whole heart";
        
        responses["work_stress"] = "Work stress is common. Here's how to manage it:\\n\\n✓ Prioritize ruthlessly - focus on what matters\\n✓ Break big tasks into smaller steps\\n✓ Take regular breaks throughout the day\\n✓ Set boundaries between work and life\\n✓ Communicate concerns to your manager";
        
        responses["relationship_stress"] = "Relationships matter, but so does your peace:\\n\\n💬 Practice open, honest communication\\n🚪 Set boundaries with love and clarity\\n👥 Consider professional counseling if needed\\n⏰ Invest time in the relationship\\n❤️ Remember what you love about them";
        
        responses["financial_stress"] = "Money worries are real. Here's what helps:\\n\\n📊 Create a budget (knowledge = power)\\n🎯 Set small, achievable financial goals\\n💼 Seek advice from a financial advisor\\n✓ Focus on what you can control\\n💪 Remember: Money is one aspect of life";
        
        responses["time_management"] = "Time is your most valuable resource:\\n\\n⏱️ Pomodoro Technique (25 min work, 5 min break)\\n📋 Eisenhower Matrix (urgent vs important)\\n🔗 Batch similar tasks together\\n❌ Learn to say no gracefully";
        
        responses["focus_techniques"] = "Deep focus is a superpower:\\n\\n🔇 Eliminate distractions - phone, notifications\\n💼 Create a dedicated work space\\n🛡️ Use website blockers during focus time\\n🧘 Practice mindfulness before deep work";
        
        responses["goal_setting"] = "Set goals that inspire you:\\n\\n🎯 SMART Framework: Specific, Measurable, Achievable, Relevant, Time-bound\\n📈 Break big dreams into small milestones\\n📅 Review and adjust monthly\\n🎉 Celebrate progress, not just completion";
        
        responses["therapy_types"] = "Different therapies for different needs:\\n\\n🧠 CBT - Change thought patterns\\n🧠 DBT - Build emotional skills\\n🧠 Psychodynamic - Explore your past\\n🧠 Humanistic - Your potential\\n🧠 Group Therapy - Shared healing";
        
        responses["finding_therapist"] = "Finding the right therapist:\\n\\n✓ Ask your doctor for referrals\\n✓ Check Psychology Today's directory\\n✓ Use therapy platforms (BetterHelp, Talkspace)\\n✓ Verify credentials and specializations\\n✓ Consider your budget and insurance";
        
        responses["online_therapy"] = "Therapy at your fingertips:\\n\\n💻 Talkspace - Licensed therapists\\n💻 BetterHelp - Flexible sessions\\n💻 Wysa - AI + human support\\n💻 Many therapists now offer video sessions\\n💻 Check insurance coverage";
    }

public:
    MindCareBot() {
        initializeMenus();
        initializeResponses();
    }

    string getMenuMessage(const string& menuKey) const {
        auto it = menus.find(menuKey);
        if (it != menus.end()) {
            return it->second.message;
        }
        return "Welcome to MindCare. I'm here to help.";
    }

    string getMenuOptions(const string& menuKey) const {
        auto it = menus.find(menuKey);
        if (it != menus.end()) {
            string result = "{";
            bool first = true;
            for (const auto& option : it->second.options) {
                if (!first) result += ",";
                result += "\"" + escapeJSON(option.first) + "\":\"" + escapeJSON(option.second) + "\"";
                first = false;
            }
            result += "}";
            return result;
        }
        return "{\"Back\":\"main\"}";
    }

    string getResponse(const string& responseKey) const {
        auto it = responses.find(responseKey);
        if (it != responses.end()) {
            return it->second;
        }
        return "I'm not sure how to help with that yet. Please choose another option.";
    }

    bool isValidMenu(const string& menuKey) const {
        return menus.find(menuKey) != menus.end();
    }

    bool isValidResponse(const string& responseKey) const {
        return responses.find(responseKey) != responses.end();
    }
};


int main() {
 
    cout << "Content-Type: application/json; charset=UTF-8\r\n";
    cout << "Cache-Control: no-cache, no-store, must-revalidate\r\n";
    cout << "\r\n";

    try {
       
        MindCareBot bot;

        const char* queryString = getenv("QUERY_STRING");
        string query = queryString ? queryString : "";

        string menuKey = getQueryParam(query, "menu");
        
        if (menuKey.empty() || menuKey.length() > 50) {
            menuKey = "main";
        }

        
        for (char c : menuKey) {
            if (!isalnum(c) && c != '_') {
                menuKey = "main";
                break;
            }
        }

    
        string type = getQueryParam(query, "type");
        if (type.empty()) {
            type = "menu";
        }

    
        cout << "{";
        cout << "\"success\":true,";
        cout << "\"type\":\"" << type << "\",";
        cout << "\"menu_key\":\"" << escapeJSON(menuKey) << "\",";
        
        if (type == "response") {
            string responseKey = getQueryParam(query, "response");
            string response = bot.getResponse(responseKey);
            cout << "\"message\":\"" << escapeJSON(response) << "\"";
        } else {
            string message = bot.getMenuMessage(menuKey);
            string options = bot.getMenuOptions(menuKey);
            cout << "\"message\":\"" << escapeJSON(message) << "\",";
            cout << "\"options\":" << options;
        }
        
        cout << "}";

    } catch (const exception& e) {
       
        cout << "{";
        cout << "\"success\":false,";
        cout << "\"error\":\"An error occurred. Please try again.\"";
        cout << "}";
    }

    return 0;
}