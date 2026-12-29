#include "Dialogue.h"
#include "Player.h"
#include <vector>
#include <string>
#include <random>

static std::mt19937& rng() {
    static std::mt19937 engine(std::random_device{}());
    return engine;
}

std::string pickRandom(const std::vector<std::string>& options) {
    if (options.empty()) return "";
    std::uniform_int_distribution<size_t> dist(0, options.size() - 1);
    return options[dist(rng())];
}

static const std::vector<std::string> PRESTIGE_P1 = {
    "Back at the table. Good.",
    "You know the rules. Still.",
    "Same table. Same game. Same you.",
    "Here we go again.",
    "The cards missed you. I didn't."
};

static const std::vector<std::string> PRESTIGE_P2 = {
    "You've been here a while now. Most don't last this long.",
    "The house is starting to recognize you. That's not always a compliment.",
    "Still at it. I respect that. I don't understand it, but I respect it.",
    "You're becoming a regular. The house doesn't usually get regulars.",
    "Back again. I'd ask why, but I think I already know."
};

static const std::vector<std::string> PRESTIGE_P3 = {
    "Still here. I'd say I'm surprised, but I'm not.",
    "You're starting to feel like furniture. The good kind.",
    "You keep coming back. Most people figure it out by now.",
    "You don't play like someone who's losing. You never did."
};

static const std::vector<std::string> PRESTIGE_P4 = {
    "You again. At this point I should charge rent.",
    "We've done this dance. You know the steps. So do I.",
    "I've stopped pretending to be surprised when you walk in.",
    "Same chair. Same face. Same story. Let's get on with it."
};

static const std::vector<std::string> PRESTIGE_P5 = {
    "Five times. You really don't know when to stop, do you.",
    "I'll deal. You'll play. Same as always. Same as before.",
    "You could walk away, you know. You won't. But you could.",
    "At some point this stops being a game. For one of us.",
    "I don't know what you're looking for. I don't think you do either."
};

static const std::vector<std::string> OPENING_ALLIN_POST = {
    "All in again. You know how this works.",
    "Betting it all. Some things never change.",
    "All in. Bold as ever."
};

static const std::vector<std::string> OPENING_ALLIN_PRE = {
    "All in? Bold. Stupid, but bold.",
    "Everything on the line. I like it.",
    "All in. Let's see if you've got the nerve.",
    "Going for broke? Fine by me.",
    "Everything you've got. One hand.",
    "The whole stack on the table. Let's see.",
    "Bold move. Reckless. My favorite kind.",
    "All in. Win big or walk home empty."
};

static const std::vector<std::string> OPENING_MIN = {
    "Really? That's your play?",
    "One chip. You're really going for it.",
    "A single chip. Bold strategy.",
    "One chip. The house pays the rent on bets like this.",
    "Minimum bet. Minimum effort.",
    "Playing it safe, huh? Respect. No one else does.",
    "A single chip. Bold strategy. Not a good one, but bold.",
    "Bruh."
};

static const std::vector<std::string> OPENING_POST = {
    "Back for more, {name}?",
    "The house remembers you, {name}. Fondly, even.",
    "What brings you back? Boredom?",
    "You know this table better than most.",
    "Here we go again."
};

static const std::vector<std::string> OPENING_PRE = {
    "Let's see what you've got.",
    "Careful now, the deck is feeling cold.",
    "The house always has an ace up its sleeve.",
    "Feeling lucky today, kid?",
    "Don't go blowing all your chips at once.",
    "Another hand. Another chance to lose.",
    "You're still here? Good.",
    "The cards don't care about you. Neither do I.",
    "Place your bets. Or don't. Your call.",
    "Let's see if tonight's any different.",
    "Same table. Same rules. Same outcome, probably.",
    "You've got that look. The desperate kind.",
    "The house is patient. Very patient.",
    "Take your time. The debt isn't going anywhere.",
    "Alright. Show me what you've got.",
    "Careful now. The deck's feeling cold tonight.",
    "You're still here? Good. I was getting bored.",
    "Let's see if tonight's any different. It won't be.",
    "You've got that look. The desperate kind. I like it.",
    "Take your time. The debt isn't going anywhere. Neither am I.",
    "Another one. Let's make it interesting.",
    "You ever think about quitting? Don't answer that.",
    "Cards are shuffled. Luck's not.",
    "You look like a man with a plan. Plans are cute.",
    "You know the rules better than most. Funny, that.",
    "I'd ask how you ended up here, but I think I already know.",
    "Funny seeing you on that side."
};

static const std::vector<std::string> ALLIN_WIN_POST = {
    "All in. And you took it. Of course.",
    "Doubled again. You make it look easy.",
    "Everything on the line and you still win. Showoff."
};

static const std::vector<std::string> ALLIN_WIN_PRE = {
    "All in... and you won. Hm.",
    "The whole stack. Doubled. Don't let it go to your head.",
    "Bold. And lucky. Dangerous combination.",
    "You just doubled your entire worth. Remember that feeling.",
    "You bet everything. And got it back. Twice.",
    "That's the kind of move that ends lives. Yours, usually.",
    "Well. Look at that.",
    "Don't ever do that again."
};

static const std::vector<std::string> ALLIN_LOSS_POST = {
    "All in and out. Even now.",
    "Lost it all again. And you're still smiling.",
    "Bold as ever. Same result."
};

static const std::vector<std::string> ALLIN_LOSS_PRE = {
    "All in... and it's gone. All of it.",
    "The whole stack. Down the drain.",
    "That's the game, kid. Nothing left to bet.",
    "Back to the bottom. Or the Black Market.",
    "Everything. Gone. In one hand.",
    "You knew the risk. It didn't pay off.",
    "That's what happens. Remember that.",
    "Start over. The house will wait."
};

static const std::vector<std::string> DEALER_BUST_POST = {
    "Busted. Still happens.",
    "Over. You take it, {name}.",
    "The house breaks. It happens."
};

static const std::vector<std::string> DEALER_BUST_PRE = {
    "Busted. The deck turned on me.",
    "Over. Take it. This round is yours.",
    "Well. That's embarrassing.",
    "The house breaks. Enjoy it while it lasts.",
    "Hm. First time for everything.",
    "Over. Just over.",
    "The dealer makes mistakes too. Occasionally.",
    "Take the chips. Don't gloat.",
    "You got lucky. I'll admit it.",
    "One for you. It happens."
};

static const std::vector<std::string> WIN_POST = {
    "Nice one, {name}.",
    "You're still good at this.",
    "Well played, {name}.",
    "Take it. You've earned the right.",
    "Nice one.",
    "You're still good at this.",
    "Well played.",
    "Take it. You've earned the right.",
    "Another one. You make it look easy. It isn't.",
    "You're not even sweating. That's the scary part.",
    "You're good at this. You always were, weren't you."
};

static const std::vector<std::string> WIN_HUGE = {
    "...noted.",
    "Hm. That's a big one.",
    "The house remembers this.",
    "Don't get used to it.",
    "Big bet. Big win. Big trouble.",
    "That stings. For me.",
    "Alright, you've got my attention.",
    "Enjoy it. It won't last."
};

static const std::vector<std::string> WIN_PRE = {
    "Got lucky.",
    "You beat me clean. Nice hand.",
    "Hmph. Enjoy it.",
    "The deck likes you tonight.",
    "Fine. Take it.",
    "Not bad. Don't get comfortable.",
    "A win. Miracles happen.",
    "Not bad. Not good either. But not bad.",
    "The house doesn't like giving those out.",
    "One down. Hundreds to go.",
    "You're learning. Slowly.",
    "Alright. Not bad.",
    "Take the chips. Smile. It won't last.",
    "Enjoy this one. I'll be here when it turns."
};

static const std::vector<std::string> LOSS_POST = {
    "Tough break, {name}.",
    "The house wins. It always does.",
    "You'll get it back.",
    "Better luck next round.",
    "Tough break.",
    "The house takes its cut.",
    "You'll get it back. Maybe.",
    "Better luck next round.",
    "Don't take it personally. We never did."
};

static const std::vector<std::string> LOSS_HUGE = {
    "Ouch. That one hurt.",
    "Half your stack. Gone.",
    "That's a big loss. Even I felt that.",
    "You'll remember this one.",
    "The kind of loss that keeps people up at night."
};

static const std::vector<std::string> LOSS_PRE = {
    "House takes this round.",
    "Better luck next time.",
    "The deck is cold tonight.",
    "You'll get 'em next hand.",
    "Predictable.",
    "The house wins. As always.",
    "That's how it goes.",
    "Stack's looking thinner.",
    "Another one for the house.",
    "You're not making this easy on yourself.",
    "The cards don't love you back.",
    "Back to work.",
    "House takes this round.",
    "Better luck next time.",
    "The deck is cold tonight. For you, anyway.",
    "You'll get 'em next hand. Probably not.",
    "Predictable.",
    "The house wins. As always.",
    "That's how it goes.",
    "Stack's looking thinner.",
    "Another one for the house. We're keeping count.",
    "You're not making this easy on yourself.",
    "The cards don't love you back.",
    "Back to work.",
    "Ouch. That one stung a little, didn't it.",
    "You blinked. Never blink.",
    "The house sends its regards.",
    "Don't take it personally. We never did."
};

static const std::vector<std::string> PUSH_POST = {
    "Push. Still even.",
    "Tie. Happens.",
    "Nobody wins. Nobody loses.",
    "Push. Still even.",
    "Tie. Happens.",
    "A wash. You're still standing. That's enough.",
    "Even. I'll take that. I don't get a lot of evens."
};

static const std::vector<std::string> PUSH_PRE = {
    "A push. We trade even.",
    "Tie. Nobody wins, nobody loses.",
    "Dead even. How boring.",
    "A wash. Try again.",
    "Same score. The house shrugs.",
    "A tie. Almost as bad as losing.",
    "Even. You'll try again.",
    "Nobody wins. That's rare.",
    "Close, but no payout.",
    "The cards were kind to both of us.",
    "A push. We trade even.",
    "Tie. Nobody wins, nobody loses.",
    "Dead even. How boring.",
    "A wash. Try again.",
    "Same score. The house shrugs.",
    "A tie. Almost as bad as losing.",
    "Even. You'll try again. They always do.",
    "Nobody wins. That's rare.",
    "Close, but no payout.",
    "The cards were kind to both of us. Don't get used to it.",
    "Push. Reset. Again.",
    "We match. That doesn't happen often. Remember it."
};

static const std::vector<std::string> ENDING_P0 = {
    "Well.",
    "Look at that.",
    "Most people don't come back from a debt like yours.",
    "They disappear. Or worse.",
    "But you? You sat down. You played. You paid.",
    "Huh."
};

static const std::vector<std::string> ENDING_P1 = {
    "Well.",
    "Look at that.",
    "You did it again.",
    "Most people don't come back once. You came back twice.",
    "I'd ask why, but I don't think you know either.",
    "Huh."
};

static const std::vector<std::string> ENDING_P2 = {
    "Well.",
    "Look at that.",
    "Three times now.",
    "I've seen people pay off a debt. I've seen people pay off two. Three is...",
    "Three is unusual.",
    "Huh."
};

static const std::vector<std::string> ENDING_P3 = {
    "Well.",
    "Look at that.",
    "Four times.",
    "I used to keep track of the ones who did this. I stopped.",
    "There weren't enough of them.",
    "Huh."
};

static const std::vector<std::string> ENDING_P4 = {
    "You're still here.",
    "I don't mean at the table. I mean here. In this. In all of it.",
    "Well.",
    "Look at that.",
    "Five times.",
    "You know, I've been doing this a long time. Longer than you'd think.",
    "I've never seen anyone make it to five.",
    "I don't know what that means. I don't think I want to know.",
    "But I'll tell you one thing.",
    "You're not playing to win anymore. You're playing for something else. I just don't know what.",
    "Huh."
};

static const std::vector<std::string> ENDING_P5 = {
    "You came back.",
    "Of course you did.",
    "I've been thinking about you. Between hands. Between players. Between...",
    "Between whatever this is.",
    "Well.",
    "Look at that.",
    "Six times.",
    "You know, I used to think this table was a punishment.",
    "For you. For me. For whoever was sitting in the chair.",
    "Now I think it's just a table.",
    "And we're just the people who sit at it.",
    "But I remember when you weren't sitting at it.",
    "Not as a player. Not as a debtor.",
    "As something else. Something the house used.",
    "You were good at it. Then you weren't.",
    "You got soft.",
    "So I put you here.",
    "I'll put someone else here when you're done.",
    "That's not a threat. That's just how the house works.",
    "Huh."
};

static const std::vector<std::string> ENDING_SG = {
    "You did it.",
    "All of it.",
    "Every last thing this table had to give.",
    "I've been dealing a long time.",
    "Longer than the cards. Longer than the felt.",
    "I've watched people win.",
    "I've watched people lose.",
    "I've watched people pay off debts they had no business paying off.",
    "But I've never watched anyone take everything.",
    "Not just the chips.",
    "Not just the debt.",
    "Everything. The items. The badges.",
    "The little trophies you weren't supposed to be able to collect all at once.",
    "You weren't supposed to be able to do that.",
    "I don't mean it was hard.",
    "I mean it wasn't built for it.",
    "The house doesn't make a chair for the person who finishes the game.",
    "But here you are.",
    "In the chair.",
    "And I don't know what to do with you.",
    "I've dealt a lot of hands.",
    "I've never dealt one that mattered.",
    "This one would have.",
    "If there were one left to deal.",
    "There isn't.",
    "...",
    "Whatever that was, every hand, every chip, every bad call and lucky draw, it's done.",
    "You finished it.",
    "That's the ending.",
    "Go home.",
    "Or don't. The table's still here. It'll always be here.",
    "But you don't have to come back.",
    "...Huh."
};

static std::string pickWithName(const std::vector<std::string>& pool, const std::string& name) {
    std::string line = pickRandom(pool);
    size_t pos = line.find("{name}");
    if (pos != std::string::npos) {
        line.replace(pos, 6, name);
    }
    return line;
}

std::string getPrestigeLine(int level) {
    if (level <= 0) return "";
    if (level == 1) return pickRandom(PRESTIGE_P1);
    if (level == 2) return pickRandom(PRESTIGE_P2);
    if (level == 3) return pickRandom(PRESTIGE_P3);
    if (level == 4) return pickRandom(PRESTIGE_P4);
    return pickRandom(PRESTIGE_P5);
}

std::string getOpeningLine(bool isAllIn, bool isMinBet, bool isTwoBet, bool hasBeatenGame, int prestigeLevel) {
    if (prestigeLevel > 0) {
        return getPrestigeLine(prestigeLevel);
    }

    if (isAllIn) {
        return hasBeatenGame ? pickWithName(OPENING_ALLIN_POST, playerName)
                             : pickRandom(OPENING_ALLIN_PRE);
    }

    if (isMinBet) {
        return pickRandom(OPENING_MIN);
    }

    if (isTwoBet) {
        return "Ah, two chips. You've clearly heard the one-chip line before.";
    }

    if (hasBeatenGame) {
        return pickWithName(OPENING_POST, playerName);
    }

    return pickRandom(OPENING_PRE);
}

std::string getAllInWinLine(bool hasBeatenGame) {
    return hasBeatenGame ? pickRandom(ALLIN_WIN_POST) : pickRandom(ALLIN_WIN_PRE);
}

std::string getAllInLossLine(bool hasBeatenGame) {
    return hasBeatenGame ? pickRandom(ALLIN_LOSS_POST) : pickRandom(ALLIN_LOSS_PRE);
}

std::string getDealerBustLine(bool hasBeatenGame) {
    return hasBeatenGame ? pickWithName(DEALER_BUST_POST, playerName)
                         : pickRandom(DEALER_BUST_PRE);
}

std::string getWinLine(bool firstWin, bool hugeBet, bool hasBeatenGame) {
    if (firstWin) {
        return "Beginner's luck. Enjoy it while it lasts.";
    }

    if (hasBeatenGame) {
        return pickWithName(WIN_POST, playerName);
    }

    if (hugeBet) {
        return pickRandom(WIN_HUGE);
    }

    return pickRandom(WIN_PRE);
}

std::string getLossLine(bool firstLoss, bool hugeBet, bool hasBeatenGame) {
    if (firstLoss) {
        return "Welcome to the real game.";
    }

    if (hasBeatenGame) {
        return pickWithName(LOSS_POST, playerName);
    }

    if (hugeBet) {
        return pickRandom(LOSS_HUGE);
    }

    return pickRandom(LOSS_PRE);
}

std::string getPushLine(bool hasBeatenGame) {
    return hasBeatenGame ? pickRandom(PUSH_POST) : pickRandom(PUSH_PRE);
}

std::vector<std::string> getEndingSequence(int prestigeLevel) {
    if (prestigeLevel <= 0) return ENDING_P0;
    if (prestigeLevel == 1) return ENDING_P1;
    if (prestigeLevel == 2) return ENDING_P2;
    if (prestigeLevel == 3) return ENDING_P3;
    if (prestigeLevel == 4) return ENDING_P4;
    return ENDING_P5;
}

std::vector<std::string> getSuperGamblingEnding() {
    return ENDING_SG;
}