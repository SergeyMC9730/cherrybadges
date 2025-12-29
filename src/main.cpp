// #include <Geode/Geode.hpp>
// #include <string>
// #include <vector>
// #include <map>
// #include <Geode/modify/ProfilePage.hpp>
#include <alphalaneous.badges_api_reimagined/include/BadgesAPI.hpp>

using namespace geode::prelude;

namespace CGlobal {
    std::map<std::string, std::vector<std::string>> members = {
        {"unknown", {"cherryteam", "lordvadercraft", "vagunaru", 
            "maybbee", "hxkxrxdnxss",  "flame5252", "lolsshow", 
			"nikverr", "partur", "vermir24", "pes11"}}, // ct_badge_01_002.png would be loaded
        {"tech", {"dogotrigger", "jaizereal", "pineapplecat", "tobyadd"}},
        {"creator", {"eseattle", "louree", "winchester94", "kissskisss", "kanati", 
            "pufiksunduk", "akek0", "yoncawave", "beateo", "saures", "vust",
            "h4ss1um", "chrapiva", "hyperelix", "kivvvi",
			"extxzyyyy", "azhir", "leftyy", "viperarctarus",
			"hatplayer", "lawet", "sacredmode"}},
        {"musician", {"blastixcore", "enipoint"}},
        {"leader", {"qmystic", "elizabethagames", "inex"}},
        {"artist", {"maximaldash", "pineapplecat", "hantein", "helpegasus", "wintermonster"}},
        {"media", {"zhopolom", "qrosen", "maffaka", "finnonie"}},
        {"record", {"luster3", "blessedmt", "elpaan", "shadowplayerol", "midix"}}
    };

    std::vector<std::string> staff = {
        "lordvadercraft", "vagunaru", "maffaka", "qmystic", "elizabethagames", "partur",
		"extxzyyyy"
    };
/*
    template <typename T>
    bool objectExists(const T& target, const std::vector<T>& vec) {
        return std::find(vec.begin(), vec.end(), target) != vec.end();
    }

    std::string lowercaseString(std::string& _str) {
        std::string str = _str;

        for (int i = 0; i < str.length(); i++) {
            str[i] = std::tolower(str[i]);
        }

        return str;
    }

    class BadgeObject {
    public:
        CCSprite* m_sprite = nullptr;
        std::string m_role = "";
        std::string m_owner = "";

        void postSetup() {
            if (m_sprite == nullptr) return;
                
            m_sprite->setAnchorPoint({ 0.5, 0.6 });
        }
    };

    BadgeObject* setupSpriteFromUsername(std::string _username) {
        std::string username = lowercaseString(_username);
        
        bool isFound = false;
        std::string role_name;

        for (auto& [k, v] : members) {
            for (std::string& _u : v) {
                std::string u = lowercaseString(_u);

                if (u == username) {
                    isFound = true;
                    role_name = k;
                    
                    break;
                }
            }
            
            if (isFound) {
                break;
            }
        }

        if (!isFound) return nullptr;

        static std::map<std::string, std::string> spriteMap = {
            {"unknown", "CT_badge_01_002.png"_spr},
            {"tech", "CT_badge_07_001.png"_spr},
            {"creator", "CT_badge_06_001.png"_spr},
            {"artist", "CT_badge_05_001.png"_spr},
            {"slayer", "CT_badge_04_001.png"_spr},
            {"musician", "CT_badge_03_001.png"_spr},
            {"grinder", "CT_badge_02_001.png"_spr},
            {"media", "CT_badge_01_001.png"_spr},
            {"leader", "CT_badge_01_003.png"_spr},
            {"record", "CT_badge_01_001.png"_spr}
        };

        if (spriteMap.count(role_name) == 0) {
            log::error("cherry team role cannot be found for user {}: unknown role \"{}\"", _username, role_name);
            return nullptr;
        }

        std::string sprite = spriteMap[role_name];

        CCSprite* sprObj = CCSprite::create(sprite.c_str());
        if (sprObj == nullptr) {
            log::error("badge \"{}\" (linked with role \"{}\") cannot be found", sprite, role_name);

            return nullptr;
        }

        BadgeObject* bobj = new BadgeObject();
        bobj->m_owner = _username;
        bobj->m_role = role_name;
        bobj->m_sprite = sprObj;

        return bobj;
    }

    std::string currentUsername;
    BadgeObject currentBadge;
*/
}

$on_mod(Loaded) {
    // so what you do is you register all existing badges and in the other callback is where you check who gets it
    BadgesAPI::registerBadge(
        "cherry-member-badge-staff"_spr,
        "Cherry Team Staff",
        "This user is part of the <cp>cherry team staff</c>. They can suggest people <cy>to join the cherry team</c>.",
        [] {
            return CCSprite::create("CT_badge_01_003.png"_spr); // TEMPORARY PLACEHOLDER. PLEASE MAKE A NEW SPRITE ON YOUR OWN
        },
        [] (const Badge& badge, const UserInfo& info) {
            const std::vector<std::string>& staff = CGlobal::staff;
            if (std::ranges::find(staff, geode::utils::string::toLower(info.userName)) == staff.end()) return;
            BadgesAPI::showBadge(badge);
        }
    );
    BadgesAPI::registerBadge(
        "cherry-member-badge-grinder"_spr,
        "Cherry Team Star Grinder",
        "This user has a lot of stars and is a cherry team member.",
        [] {
            return CCSprite::create("CT_badge_02_001.png"_spr);
        },
        [] (const Badge& badge, const UserInfo& info) {
            const std::vector<std::string>& grinder = CGlobal::members["grinder"];
            if (std::ranges::find(grinder, geode::utils::string::toLower(info.userName)) == grinder.end()) return;
            BadgesAPI::showBadge(badge);
        }
    );
    BadgesAPI::registerBadge(
        "cherry-member-badge-showcaser"_spr,
        "Cherry Team Showcaser",
        "This user records showcases for cherry team members.",
        [] {
            return CCSprite::create("CT_badge_01_001.png"_spr);
        },
        [] (const Badge& badge, const UserInfo& info) {
            const std::vector<std::string>& record = CGlobal::members["record"];
            if (std::ranges::find(record, geode::utils::string::toLower(info.userName)) == record.end()) return;
            BadgesAPI::showBadge(badge);
        }
    );
    BadgesAPI::registerBadge(
        "cherry-member-badge-media"_spr,
        "Cherry Team Publicist (Social Media)",
        "This user <cj>runs cherry team's official accounts and/or channels</c> in <cy>GD</c>, <cy>Telegram</c>, and more.",
        [] {
            return CCSprite::create("CT_badge_01_001.png"_spr);
        },
        [] (const Badge& badge, const UserInfo& info) {
            const std::vector<std::string>& media = CGlobal::members["media"];
            if (std::ranges::find(media, geode::utils::string::toLower(info.userName)) == media.end()) return;
            BadgesAPI::showBadge(badge);
        }
    );
    BadgesAPI::registerBadge(
        "cherry-member-badge-artist"_spr,
        "Cherry Team Artist",
        "This user works on <cy>art</c> for cherry team levels.",
        [] {
            return CCSprite::create("CT_badge_05_001.png"_spr);
        },
        [] (const Badge& badge, const UserInfo& info) {
            const std::vector<std::string>& artist = CGlobal::members["artist"];
            if (std::ranges::find(artist, geode::utils::string::toLower(info.userName)) == artist.end()) return;
            BadgesAPI::showBadge(badge);
        }
    );
    BadgesAPI::registerBadge(
        "cherry-member-badge-leader"_spr,
        "Cherry Team Leader",
        "This user is a <cp>leader</c> of <cr>cherry team</c>.",
        [] {
            return CCSprite::create("CT_badge_01_003.png"_spr);
        },
        [] (const Badge& badge, const UserInfo& info) {
            const std::vector<std::string>& leader = CGlobal::members["leader"];
            if (std::ranges::find(leader, geode::utils::string::toLower(info.userName)) == leader.end()) return;
            BadgesAPI::showBadge(badge);
        }
    );
    BadgesAPI::registerBadge(
        "cherry-member-badge-musician"_spr,
        "Cherry Team Musician",
        "This user <cj>makes music</c> for cherry team levels.",
        [] {
            return CCSprite::create("CT_badge_03_001.png"_spr);
        },
        [] (const Badge& badge, const UserInfo& info) {
            const std::vector<std::string>& musician = CGlobal::members["musician"];
            if (std::ranges::find(musician, geode::utils::string::toLower(info.userName)) == musician.end()) return;
            BadgesAPI::showBadge(badge);
        }
    );
    BadgesAPI::registerBadge(
        "cherry-member-badge-creator"_spr,
        "Cherry Team Creator",
        "This user <cj>works on levels made by cherry team</c>. This player either <cp>knows the level editor very well</c> or <cb>just works on level layouts, decoration, and/or merging level parts.</c>.",
        [] {
            return CCSprite::create("CT_badge_06_001.png"_spr);
        },
        [] (const Badge& badge, const UserInfo& info) {
            const std::vector<std::string>& creator = CGlobal::members["creator"];
            if (std::ranges::find(creator, geode::utils::string::toLower(info.userName)) == creator.end()) return;
            BadgesAPI::showBadge(badge);
        }
    );
    BadgesAPI::registerBadge(
        "cherry-member-badge-technical"_spr,
        "Cherry Team Technician/Programmer",
        "This user <cj>makes mods</c> and/or <cj>software</c> for cherry team. A player with this role might also <cl>know how to work with the triggers</c>.",
        [] {
            return CCSprite::create("CT_badge_07_001.png"_spr);
        },
        [] (const Badge& badge, const UserInfo& info) {
            const std::vector<std::string>& tech = CGlobal::members["tech"];
            if (std::ranges::find(tech, geode::utils::string::toLower(info.userName)) == tech.end()) return;
            BadgesAPI::showBadge(badge);
        }
    );
    BadgesAPI::registerBadge(
        "cherry-member-badge-unknown"_spr,
        "Cherry Team Member",
        "This user is a member of cherry team.",
        [] {
            return CCSprite::create("CT_badge_01_002.png"_spr);
        },
        [] (const Badge& badge, const UserInfo& info) {
            const std::vector<std::string>& unknowns = CGlobal::members["unknown"];
            if (std::ranges::find(unknowns, geode::utils::string::toLower(info.userName)) == unknowns.end()) return;
            BadgesAPI::showBadge(badge);
        }
    );
}

/*
class $modify(XProfilePage, ProfilePage) {
    std::string getPopupTitle() {
        return "Badge Info";
    }

    void onCherryMember(CCObject *sender) {
        std::string popupTitle = getPopupTitle();

        if (CGlobal::currentUsername == "cherryteam") {
            FLAlertLayer::create(popupTitle.c_str(), "This <cj>account</c> is used for <cy>uploading all of the collabs</c> made by cherry team.", "OK")->show();

            return;
        }
        if (CGlobal::objectExists<std::string>(CGlobal::lowercaseString(CGlobal::currentUsername), CGlobal::staff)) {
            std::string text = fmt::format("{} is <cp>cherry team staff</c>. {} can suggest people <cy>to join the cherry team</c>.", CGlobal::currentUsername, CGlobal::currentUsername);

            FLAlertLayer::create(popupTitle.c_str(), text, "OK")->show();

            return;
        }

        std::string str = fmt::format("{} is the <cy>member</c> of <cr>cherry team</c>.", CGlobal::currentUsername);

        std::string role = CGlobal::currentBadge.m_role;

        if (role == "leader") {
            return onCherryLeader(sender);
        }

        std::map<std::string, std::string> roleMap1 = {
            {"tech", "technician or programmer"},
            {"creator", "decorator, layout maker or part joiner"},
            {"artist", "artist"},
            {"slayer", "demon slayer"},
            {"musician", "musician"},
            {"grinder", "star grinder"},
            {"media", "active in cherry team's social media"},
            {"record", "recording showcases for cherry team members"}
        };
        static std::map<std::string, std::string> roleMap2 = {
            {"tech", "<cj>makes mods</c> and/or <cj>software</c> for cherry team. Sometimes player with this role also <cl>know how to work with the triggers</c>"},
            {"creator", "<cj>is working on levels made by cherry team</c>. This player also <cp>can know the editor very well</c> or.. <cb>just work on level layouts or deco</c>"},
            {"artist", "is working on <cy>arts</c> for cherry team levels"},
            {"musician", "<cj>makes music</c> for cherry team levels"},
            {"media", "<cj>runs official cherry team accounts and/or channels</c> in <cy>GD</c> or <cy>Telegram</c> for example"}
        };

        if (roleMap1.count(role)) {
            str += fmt::format(" He is <cy>{}</c>.", roleMap1[role]);
        }

        if (roleMap2.count(role)) {
            str += fmt::format(" This player {}.", roleMap2[role]);
        }

        FLAlertLayer::create(popupTitle.c_str(), str, "OK")->show();
    }
    void onCherryLeader(CCObject* sender) {
        std::string title = getPopupTitle();
        std::string str = fmt::format("{} is the <cp>leader</c> of <cr>cherry team</c>.", CGlobal::currentUsername);

        FLAlertLayer::create(title.c_str(), str, "OK")->show();
    }

    void loadPageFromUserInfo(GJUserScore * a2) {
        ProfilePage::loadPageFromUserInfo(a2);
        auto layer = m_mainLayer;

        CCMenu* username_menu = typeinfo_cast<CCMenu*>(layer->getChildByIDRecursive("username-menu"));

        bool isMain = false;
        bool isLeader = false;

        std::string username = a2->m_userName;
        CGlobal::currentUsername = username;
        
        auto badge = CGlobal::setupSpriteFromUsername(username);
        if (!badge) {
            return;
        }

        CCMenuItemSpriteExtra* badgeBtn = CCMenuItemSpriteExtra::create(badge->m_sprite, this, menu_selector(XProfilePage::onCherryMember));
        badgeBtn->setID("cherry-member-badge");

        username_menu->addChild(badgeBtn);

        username_menu->updateLayout();
        updateLayout();

        badge->postSetup();

        CGlobal::currentBadge = *badge;

        delete badge;
    }
};
*/