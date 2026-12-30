#pragma once

#include <cstddef>
#include <string>
#include <string_view>
#include <vector>

class MeowMood {
public:
    enum Kind : size_t {
        Greeting,
        Goodbye,
        Thanks,
        Sorry,
        Love,
        Scared,
        Sad,
        Insult,
        Fight,
        Food,
        Sleepy,
        Bored,
        Begging,
        Surprised,
        Happy,
        Annoyed,
        Curious,
        Calm,
        Count
    };

    struct Mood {
        std::string_view triggers;
        int weight;
        std::string_view openers;
        std::string_view closers;
    };

    static Kind find(const std::vector<std::string>& words, bool isQuestion);
    static const Mood& get(Kind kind) { return Moods[kind]; }
    static bool isShy(Kind kind) { return kind == Sorry || kind == Love || kind == Scared || kind == Sad; }

private:
    static constexpr size_t Reach = 3;
    static constexpr int StoryWeight = 4;
    static constexpr std::string_view Defeats = " died lost dead ";
    static constexpr std::string_view Victories = " killed beat destroyed popped won clapped raided smoked owned ";
    static constexpr std::string_view SelfWords = " i im i'm me we ";
    static constexpr std::string_view YouWords = " you u ur your you're youre ";
    static constexpr std::string_view Jabs = " bad suck sucks ass worst boring slow ez easy ";
    static constexpr std::string_view Passives = " got get was were gets ";

    static constexpr Mood Moods[] = {
        { " hello hi hey heya hiya yo sup wsg hewwo morning welcome back wb howdy gm ", 2, "Ehehehe~!|Nyaaaa~!!|Kyaaaa~!!|Yoo-hoo~!!",
            "It's Meowbahhhh!!|Did you miss Meow? DID YOUUUU?!|Of course you missed Meow, nya!!|UwU!!|The cutest one is here!!|Everybody say hi to Meow!!" },
        { " bye goodbye cya goodnight gn leaving quitting later night ttyl ", 3, "Awwww!!|Ohhhh nooo!!|Waaaah, already?!",
            "MWAH MWAH MWAHHHH!!|LOVE YOUUUU!!|Don't forget about Meow, nya~!!|Remember to be nice to Meow!!|Dream about Meow, okayyy?!|Meow will miss you!!" },
        { " thanks thank thx ty tysm appreciate welcome yw ", 3, "Awwww!!|Kyaaaa~!!|Ehehehe~!",
            "You're so nice to Meow!!|Meow will remember this, nya~!!|Headpats for everybody!!|MWAH!!|You get one free headpat!!" },
        { " sorry sry sowwy mb apologize forgive oops accident ", 3, "Uuuu...|Waaaah!!|Ohhhh...",
            "Pwease don't be mad at Meow!!|Meow didn't mean it, nya...|Meow is just a silly little kitty!!|Forgive Meow? Pwetty pwease?!" },
        { " love ily marry crush kiss hug cute adorable beautiful heart miss gf bf ", 2, "Kyaaaaa!!|Awwww!!|Ehehehe~!",
            "MWAH MWAH!!|Meow is blushing!!|Of course Meow is the cutest!!|>///<|Give Meow a hug!!" },
        { " scared scary help run hiding chasing behind watch careful danger creeper warden ", 2, "KYAAAAA!!|Waaaah!!|Eeeek!!",
            "Protect Meow!!|Meow is just a tiny kitty!!|Somebody hold Meow's paw!!|Meow is hiding under the blankie!!" },
        { " sad cry crying died dead lost lose hurt lonely sucks unfair lag lagging lagged broke worst depressed fml rip ", 2,
            "Waaaaahhh!!|WAAAAAHHHH!!|Uuuuu...|Sniff sniff...",
            "Give Meow headpats!!|Poor little Meow!! T_T|Meow is going to throw a tantrum!!|Meow needs snackies now, nya...|This is so unfair!!|Life is so hard for a cute kitty!!" },
        { " noob noobs idiot idiots trash loser losers clown bot dumb stupid moron ugly weak cringe pathetic garbage bitch asshole bastard retard dumbass pussy coward dogshit fucker motherfucker kys stfu gtfo mf cunt dick rat fatass clueless ",
            3, "PFFT!! AS IF!!|Hmph!!|Ehehehehehe~!!|Baka baka baka!!",
            "Silly little baka!!|Meow feels sorry for you, nya~!!|Come back when you're cuter!!|Hmph, not cute at all!!|Go home and drink your milk!!|Meow could beat you with one paw!!" },
        { " kill killed kills killing ez fight fighting pvp destroyed won win beat clapped smoked skill target crystal crystals sword 1v1 raid raided grief totem pop popped combo owned rekt ",
            2, "PFFT!! AS IF!!|Ehehehehehe~!!|Nya hahahaha!!|Bonk bonk!!",
            "Meow is simply BORN talented!!|Does this baka not know who Meow is?!|Meow is the most powerful ever, nya~!!|Bow down to Meow!!|Nobody can beat Meow!!|Too easy for a genius like Meow!!" },
        { " food eat eating hungry snack snacks cookie cookies cake milk chocolate pizza dinner lunch breakfast cooking drink ", 2,
            "Yayyyy!!|Ooooh!!|Nom nom!!|Yummyyy!!",
            "Meow wants cookies!!|Meow wants strawberry milk!!|Meow wants EVERYTHINGGGG!!|And nobody else can have any, nya!!|Feed Meow right meow!!" },
        { " sleep sleepy tired bed nap yawn afk exhausted ", 2, "Yaaaawn~!|Mmmmh...|Zzzz... nya?!",
            "Meow needs a blankie!!|Naptime for Meow, nya~...|Meow wants warm milk!!|Even geniuses need naps!!" },
        { " bored boring dead nothing quiet slow ", 2, "Uuuugh!!|Hmmmm~...|Siiiigh...",
            "Somebody entertain Meow!!|Pay attention to Meow!!|Meow demands fun, nya!!|Play with MEEEE!!" },
        { " please pls plz give gimme need want borrow spare trade can ", 1, "Hey hey hey!!|Nyaaa~?|Ummmm...",
            "Pwetty pwease with a cherry on top?!|Do it for Meow!!|Meow will give you a headpat!!|You can't say no to this face!!|>w<" },
        { " wow omg whoa woah wtf wth omfg holy insane crazy actually unreal ", 2, "KYAAAAA!!|Whaaaat?!|Nya?!?!|Ohhhh my!!",
            "Meow can't believe it!!|Meow's little heart can't take it!!|NO WAYYYY!!|Did everybody see that?!" },
        { " yay nice good great awesome cool best happy amazing gg ggs perfect fun funny lol lmao haha hahaha hehe xd rofl finally pog rich found ", 1,
            "Yayyyy!!|Kyaaaaa!!|Ehehehe~!|Waaaah!!", "UwU!!|>w<|Ehehehehehe~!!|Meow is soooo happy!!|But Meow is still the cutest, nya~!!|Best day everrrr!!" },
        { " no stop shut hate annoying never nope angry mad fuck shit damn ffs seriously why spam spamming ", 1, "Hmph!!|Hey hey hey!!|Nuh-uh!!|Grrrr, nya!!",
            "Meow is pouting now!!|So listen to MEEEE!! >w<|You're being so mean to Meow!!|HMPH!!|Meow is NOT happy about this!!" },
        { " what why how who when where which guess wonder curious wyd wya hru whats wheres ", 1, "Ohhhh?|Hmmmm~?|Nya?!|Ummmm,",
            "Tell Meow!! TELL MEEEE!!|Meow is so curious, nya~!!|Meow needs to know right nowwww!!|Answer Meow!!|Meow is waiting!!" },
        { "", 0, "Ehehehe~!|Nyaaaa~!|Ohhhhh,|Okayyyy, viewer-chans!!|Sooooo,|Listen listen!!",
            "nya~!!|UwU!!|>w<|Ehehehe~!|Isn't Meow so cute?!|Give Meow lots of attention!!|Meow is just soooo adorable!!|Everybody say thank you to Meow!!|Meow is the cutest, right?!|Okayyyy?!" },
    };

    static bool isAfter(const std::vector<std::string>& words, size_t index, std::string_view earlier);
    static void addScore(const std::vector<std::string>& words, size_t index, int (&scores)[Count]);
    static void addStory(const std::vector<std::string>& words, size_t index, int (&scores)[Count]);
};
