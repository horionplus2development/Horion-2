#pragma once

#include <string>
#include <string_view>
#include <utility>
#include <vector>

class MeowWords {
public:
    enum class When { Always, AfterBe, Reply, AtStart, AtEnd };

    struct Swap {
        std::string_view words;
        std::string_view choices;
        When when;
    };

    struct Emoticon {
        std::string_view typed;
        std::string_view cute;
    };

    static bool has(std::string_view text, std::string_view part) { return text.find(part) != std::string_view::npos; }
    static bool has(std::string_view text, char part) { return text.find(part) != std::string_view::npos; }
    static bool contains(std::string_view list, std::string_view word);
    static bool isCommon(std::string_view word);
    static bool isLetter(char letter);
    static bool isUpper(char letter);
    static bool isDigit(char letter);
    static std::string lowercase(std::string_view text);
    static std::string uppercase(std::string_view text);
    static bool isKnown(std::string_view word);
    static std::string normalize(std::string_view word);
    static char undisguise(char letter);
    static bool isEnglish(const std::vector<std::string>& words);
    static std::string uncensor(std::string_view typed);
    static const Swap* findSwap(std::string_view word) { return find(Swaps, word); }
    static const Swap* findCurse(std::string_view word) { return find(Curses, word); }
    static const Swap* findPhrase(std::string_view words) { return find(Phrases, words); }
    static const Swap* findCursePhrase(std::string_view words) { return find(CursePhrases, words); }
    static std::string_view findEmoticon(std::string_view typed);

    static constexpr std::string_view Common =
        " the a an and or but if then than that this these those there here where when why how what who whom whose which while with without within about above "
        "across after again against all almost alone along already also always am any anybody anyone anything anyway are around as ask at away back bad be "
        "because been before behind being below best better between big both bring bro bruh bye call came can cant care chat check chill clear clip close cold "
        "come cool cope could cry cute dad dam damn dark data day dead deal dear did die died diff different dirt do does dog done dont door down drop dude "
        "dumb each ear early easy eat edit else end enough even ever every everybody everyone everything ew face fact fair fake fall far fast fat feel few "
        "fight final find fine first fix flat fly follow food foot for free friend from front fuck full fun funny game gave get give glad go god going gone "
        "gonna good got gotta great group grow guess guy guys had half hand hang happy hard has hate have having he head hear heart hell hello help her hers "
        "hey hi high him his hit hold home hope hot hour house huge human hurt idea idk idc im in inside instead into is it its ive job join joke jump just "
        "keep kept key kick kid kill killed kind kinda knew know lag land large last late later laugh lead learn leave left less let lets level life light "
        "like line link list listen little live loading log lol lmao long look lose loser lost lot loud love low luck mad made main make mama man many "
        "map matter may maybe me mean men mess mid might mind mine miss mode mom money month more most move much music must my myself name near need never new "
        "news next nice night no nobody none noob nope nor normal not nothing now number of off oh ok okay old omg on once one online only open other our out "
        "over own part party pass past pay people person pick place plan play player please point poor pop post power pretty prob probably problem pull pure "
        "push put quick quiet quit quite rat rate read ready real really reason red reply rest rich ride right road rock room run sad safe said same save "
        "saw say says scared school see seem seen self send sent server set shall share she shit shop short shot should show shut sick side since sir sit skill "
        "sleep slow small smart so some somebody someone something soon sorry sound speak spot stand start stay step still stop story strong stuff "
        "stupid such suck sup super sure swear switch take talk team tell test text thank thanks their them themselves they thing think thought three through "
        "time tired to today together told tomorrow too took top touch toxic trash tree trick tried true trust truth try turn two type ugly under until up upon "
        "us use used user very video voice wait wake walk wall wanna want warm was wash waste watch water way we weak wear week weird welcome well went were "
        "wet whatever wide will win wish wit won word work world worse worst would wow write wrong yeah year yes yesterday yet you young your yours yourself "
        "zero able account actually add admin afk age agree air alive allow alt amazing angry animal another answer apart area arm army art attack aura awesome "
        "awake baby bag baka ball ban bank bar basic battle beat beautiful bell bet black blue board boat body bomb boring born bottom bottle bowl box boy "
        "brain brand break bright broke broken brother brown bug bunch burn bus busy buy cap car card carry case catch cause chance change cheap cheat choice "
        "choose clean cloud coin color combo control cook corner correct cost couple cover crash crazy cross crowd cut dance danger death deep delete dirty "
        "doubt draw dress drink drive dry duck dust earth edge effect egg eight empty enemy enjoy error escape evil exact except expect explain extra eye "
        "fail family famous farm favorite fear field fill five floor focus force forever forget form forward found four fresh fruit future gay gift girl "
        "goat goose goodbye grab grass green grey ground guard gun hair hat health heavy height hide hill history honest hop hunt hurry insane jail "
        "joined judge juice jungle keyboard killer kiss kit lady laptop law lazy legit letter lie lift lion lips loan local lock logic lonely lord loss machine "
        "magic mail major mark market master match max meal meat meet member message metal middle milk min minute mirror missing monkey moon morning "
        "mother motion mouse mouth movie nature neck nerd nose note notice numb offer office order pack page pain paint pair paste path peace pen perfect "
        "phone photo picture piece ping pink pizza plane plant plate pocket poison police pot print private prize promise proof proud public punch "
        "purple question race radio random rank rare raw reach record remember repair report rice ring risk rob robot role roll roof rope round rule rush salt "
        "scam scary score screen search second secret sell sense serious seven shape sharp shift ship shirt shoe shoot shoulder shy silver simple sing "
        "sister six size skip smell smile smoke smooth snake soft solid song space special speed spell spend spin split sport spread spring square stage stair "
        "steal steel stick store strange street stream strike stuck study style sucks summer sun sweet swim system tail tall tap target task taste teach tech "
        "ten tennis thick thin throw tiny toe tonight total tower town toy track train travel treat trip truck tube twist unit update van version view visit "
        "vote war weapon weather weight west white whole wife wild wing winter wire woman wonder worry worth yell yellow zone anvil apple armor arrow auto axe "
        "bamboo base bat beacon bed bedrock bee block blood bone book boots border bow bread bridge bucket build builder cactus cake cat cave chain chest "
        "chicken chorus city claim clay coal cobble command compass copper coral coords cow craft creative creeper crossbow crystal desert diamond dig "
        "dimension dragon dupe dye elytra emerald enchant ender enderman ending explode fire firework fish flint flower forest fortress fox frame furnace "
        "gapple gear ghast glass gold golden golem gravel hack hacker helmet hoe hole hopper horse hunger ice ingot iron island item kelp ladder lake lapis "
        "lava leather lever loot magma mango mansion melon mob mountain mushroom nether netherite obsidian ocean ore outpost paper pearl phantom pickaxe "
        "pickle pig piglin pillager piston plains portal potion pvp quartz raid rail rain ravager redstone river rocket sand scaffold sculk seed shears "
        "sheep shield shulker sign silk skeleton skin slime snow soul spawn spawner spider sponge squid stack stone strength string sugar surround "
        "survival sword table thunder tnt tool torch totem trade trap trident tunnel turtle vault village villager vine warden warp web wheat wind witch wither "
        "wolf wood wool zombie ";
    static constexpr std::string_view Slang =
        " owner admin mod staff unban unmute mute tpa tpaccept tho thru ohh oof yikes welp meh  fr frl ngl tbh ppl wat wut sec inv dms abt gib sus pog poggers lit irl ofc cmon lemme gimme dunno sum ima imma ngl smh jk np yw wyd hru hmm hmmm uhh umm ahh aww "
        "nvm pvping hacks hax mats obby eggs gaps apples crits combat clutch cracked goated cringe based mid bot bots ";
    static constexpr std::string_view NameLike =
        " shadow dream legend crafty hero lucky ninja savage pirate knight angel demon devil viper falcon eagle tiger bear shark cobra hawk raven frost phoenix titan reaper sniper assassin warrior wizard hunter ghost monster storm panda rogue nova blaze ace chief captain sunny rose lily ruby jade amber melody star sky king queen prince boss doc rocky bunny ";
    static constexpr std::string_view UnchangedVerbs =
        " was were had did went saw got made killed found took came said thought knew gave lost won died told ran felt left kept heard bought built brought "
        "caught slept spent sent sat stood understood wrote broke spoke stole threw flew grew drew drank drove rode sold held met paid lied fell fought ate "
        "woke wore hid became began chose forgot forgave froze shook sang sank swam stuck struck hung dug bit blew bet hurt led meant ";
    static constexpr std::string_view Modals =
        " can did could will would should shall may might must cannot cant can't couldnt couldn't wont won't wouldnt wouldn't shouldnt shouldn't didnt didn't wasnt "
        "wasn't hadnt hadn't mustnt mustn't used ";
    static constexpr std::string_view NotVerbs =
        " and or but if in on at to of for from with the a an this that these those it he she they we you i me my who what when where why how not no so too "
        "then than as by about because cause bc lol lmao bro man here there now again alone ok okay please pls btw tho though out up down off into over under "
        "all both ";
    static constexpr std::string_view Adverbs =
        " lowkey highkey fucking fuckin definitely def clearly obviously barely simply seriously finally just really never always still also only actually literally probably even already kinda totally honestly legit almost usually sometimes ";
    static constexpr std::string_view BeWords =
        " is are was were be been being am im i'm not isnt isn't arent aren't wasnt its it's thats that's this theyre they're hes he's shes she's youre you're ur so too very really super duper feel feels feeling look looks real pretty absolute actual such ";
    static constexpr std::string_view OwnWords = " is are was were be been not of its it's thats that's theyre they're this ";
    static constexpr std::string_view Verbs =
        " go get take make kill eat build destroy steal grab leave come run hide win lose say tell give find keep throw break craft mine die cry"
        " sleep see know think want need hate love bring buy sell send wait start stop try use equip heal raid grief dupe explode teleport tp carry"
        " protect defend attack chase follow join quit rejoin collect gather place open close enchant repair upgrade respawn escape become feel hear"
        " watch play enjoy ignore laugh forget remember ";
    static constexpr std::string_view Subjects = " he she they we you u it who that if because cuz bc when while i im hes shes theyre youre its there ";
    static constexpr std::string_view QuestionWords = " who what where why how which whos whats wheres hows wyd wya wbu hbu hru wym wdym ";
    static constexpr std::string_view AskingBe = " happened is are r was were am isnt isn't arent aren't wasnt wasn't ";
    static constexpr std::string_view Persons = " you u i we they he she anyone anybody someone somebody ";
    static constexpr std::string_view OrderWords = " do dont don't have ";
    static constexpr std::string_view Intensifiers = " so too very really super duper real pretty ";
    static constexpr std::string_view YoureFollowers =
        " a an the so not bad good too very such just gonna going noob trash dumb stupid ugly cute cringe weird annoying mad welcome dead right wrong lying weak ez easy lucky mean garbage clueless crazy funny nice cool smart hacking cheating ";
    static constexpr std::string_view QuestionSubjects = " you u i we they he she it anyone anybody someone somebody this that the meow there your ur my ";
    static constexpr std::string_view Negations =
        " not dont don't never no isnt isn't aint ain't cant can't didnt didn't doesnt doesn't wasnt wasn't without hardly wont won't ";
    static constexpr std::string_view NotStretched =
        " the and with for are was were has had that this can will is it its but if from than then them they have does did who which while into onto"
        " about would could should ";
    static constexpr std::string_view SilentVowelStarts = " one once uni unit unique use used user useful usual uwu ";
    static constexpr std::string_view LoginWords = " login register changepassword ";
    static constexpr std::string_view WouldVerbs = " love like rather say be have never prefer want do go ";
    static constexpr std::string_view IngVerbs = " bring sing ring swing cling fling sting ";
    static constexpr std::string_view QuestionStarts = " did do are can will would could have should were dont don't cant can't ";
    static constexpr std::string_view Honorifics = " chan kun san sama senpai sensei ";
    static constexpr std::string_view Articles = " a an the my your his her our their this that these those some any each every one no more ";
    static constexpr std::string_view BeforeNames =
        " hey hi hello yo sup thanks thank ty thx bye cya gn sorry gg gj wp nice ask asked tell told kill killed trust with from follow tp love hate and by bro help where wheres "
        "where's is was fuck stfu add invite unban ban carry fight target miss for to ";
    static constexpr std::string_view Greetings = " hey hi hello yo sup thanks thank ty thx bye cya gn sorry gg wp ask tell ";
    static constexpr std::string_view NotNicknames =
        " bro man guy guys dude girl boy everyone all chat there owner admin mod vip mvp member staff helper builder default player guest ";
    static constexpr std::string_view AfterNames =
        " is was has can cant did didnt do does doesnt come stop pls please u you your what where why are will said says got just logged left joined died killed wanna went and ";

private:
    static constexpr std::pair<char, char> Disguises[] = { { '@', 'a' }, { '4', 'a' }, { '3', 'e' }, { '1', 'i' }, { '!', 'i' }, { '0', 'o' }, { '$', 's' }, { '5', 's' },
        { '7', 't' } };
    static constexpr size_t ShortestLaugh = 4;
    static constexpr size_t FewWords = 3;
    static constexpr std::string_view Blanks = "*#%_-";
    static constexpr std::string_view Disguised = " noob noobs idiot idiots trash loser losers hacker hackers cheater stupid moron ";

    template <size_t Count> static const Swap* find(const Swap (&swaps)[Count], std::string_view words) {
        for (const Swap& swap : swaps) {
            if (swap.words == words) return &swap;
        }
        return nullptr;
    }

    static std::string findLaugh(std::string_view word);
    static std::string shortenRuns(std::string_view word, size_t longest, size_t shortened);
    static bool looksLike(std::string_view typed, std::string_view word);

    static constexpr Swap Swaps[] = {
        { "hello", "hewwo|hewwoooo~|hewwooo", When::Always },
        { "hi", "hewwo|hai hai|haiii~", When::Always },
        { "hii", "hewwooo~", When::Always },
        { "hey", "heyyy|haiii", When::Always },
        { "heya", "hai hai", When::Always },
        { "hiya", "haiii~", When::Always },
        { "yo", "yoo-hoo~", When::AtStart },
        { "sup", "what's uppies", When::AtStart },
        { "wsg", "what's uppies", When::Always },
        { "howdy", "howdy-nya", When::Always },
        { "morning", "mewning", When::Reply },
        { "wb", "welcome back, nya~", When::Always },
        { "bye", "bye-byeee|byeeeee", When::Always },
        { "goodbye", "bye-byeee", When::Always },
        { "cya", "see you soonies", When::Always },
        { "gn", "nighty night~", When::Always },
        { "goodnight", "nighty night", When::Always },
        { "gm", "good mewning", When::Always },
        { "ttyl", "talk to you later, nya~", When::Always },
        { "lol", "ehehehe~", When::Always },
        { "lmao", "nya hahaha~", When::Always },
        { "lmfao", "NYA HAHAHA", When::Always },
        { "rofl", "nya hahaha~", When::Always },
        { "haha", "ehehehe~", When::Always },
        { "hahaha", "nya hahaha~", When::Always },
        { "hehe", "ehehe~", When::Always },
        { "xd", "ehehe~", When::Always },
        { "gg", "gg, nya~", When::Always },
        { "ggs", "ggs, nya~", When::Always },
        { "wp", "well playyyed", When::Always },
        { "gj", "good jobbb", When::Always },
        { "ez", "too easyyy", When::Always },
        { "easy", "too easyyy", When::Reply },
        { "omg", "kyaaaa~", When::Always },
        { "omfg", "KYAAAAA", When::Always },
        { "wow", "waaaah", When::Always },
        { "woah", "waaaah", When::Always },
        { "whoa", "waaaah", When::Always },
        { "yay", "yayyyy", When::Always },
        { "oops", "oopsie", When::Always },
        { "oop", "oopsie", When::Always },
        { "yes", "yesss|yus yus", When::Always },
        { "yeah", "yus|yeahhh", When::Always },
        { "yep", "yuppers", When::Always },
        { "yup", "yuppers", When::Always },
        { "yea", "yus", When::Always },
        { "ye", "yus", When::Always },
        { "ya", "yus", When::Reply },
        { "sure", "okie dokie", When::Reply },
        { "true", "so true, nya", When::Reply },
        { "no", "noooo|nuh-uh", When::Reply },
        { "nope", "nopies", When::Always },
        { "nah", "nuh-uh", When::Always },
        { "ok", "okayyy", When::Always },
        { "okay", "okayyy|okie dokie", When::Always },
        { "k", "okayyy", When::Reply },
        { "kk", "okie dokie", When::Always },
        { "alr", "alrightyyy", When::Always },
        { "alright", "alrightyyy", When::Reply },
        { "bet", "okie dokie", When::Reply },
        { "please", "pwease|pretty pwease", When::Always },
        { "pls", "pwease", When::Always },
        { "plz", "pwease", When::Always },
        { "plss", "pretty pwease", When::Always },
        { "sorry", "sowwy", When::Always },
        { "sry", "sowwy", When::Always },
        { "mb", "oopsie, Meow's bad", When::Always },
        { "thanks", "thankies|arigato", When::Always },
        { "thx", "thankies", When::Always },
        { "ty", "thankies", When::Always },
        { "tysm", "thankies so so much", When::Always },
        { "np", "no problem, nya~", When::Always },
        { "yw", "you're welcome, nya~", When::Always },
        { "love", "love love love|wuv", When::Always },
        { "ily", "Meow loves you", When::Always },
        { "best", "bestest", When::Always },
        { "worst", "most uncute", When::Always },
        { "better", "more purrfect", When::AfterBe },
        { "cool", "super cool|adorable", When::AfterBe },
        { "nice", "super nice|so cute", When::AfterBe },
        { "good", "super good|purrfect", When::AfterBe },
        { "bad", "so not cute|super bad", When::AfterBe },
        { "boring", "such a snoozefest", When::AfterBe },
        { "perfect", "purrfect", When::Always },
        { "amazing", "amazinggg", When::Always },
        { "great", "amazinggg", When::AfterBe },
        { "awesome", "pawsome", When::Always },
        { "funny", "silly", When::AfterBe },
        { "fast", "zoomy", When::AfterBe },
        { "slow", "slowpoke-y", When::AfterBe },
        { "pretty", "super pretty", When::AfterBe },
        { "cute", "super duper cute", When::AfterBe },
        { "smart", "super smart", When::AfterBe },
        { "strong", "super strong", When::AfterBe },
        { "weak", "itty bitty and weak", When::AfterBe },
        { "small", "itty bitty", When::Always },
        { "tiny", "teeny tiny", When::Always },
        { "little", "itty bitty|little", When::Always },
        { "big", "biggg", When::Always },
        { "huge", "ginormous", When::Always },
        { "very", "super duper", When::Always },
        { "really", "really really", When::Always },
        { "so", "sooo", When::Always },
        { "friend", "fwiend", When::Always },
        { "friends", "fwiends", When::Always },
        { "homie", "bestie", When::Always },
        { "homies", "besties", When::Always },
        { "guys", "viewer-chans", When::Always },
        { "chat", "viewer-chans", When::AtStart },
        { "everyone", "everybody", When::Always },
        { "yall", "all you viewer-chans", When::Always },
        { "bro", "silly", When::Always },
        { "bruh", "hmph", When::Always },
        { "dude", "silly", When::Always },
        { "mate", "silly", When::Always },
        { "buddy", "silly", When::Always },
        { "food", "snackies", When::Always },
        { "eat", "nom", When::Always },
        { "eats", "noms", When::Always },
        { "tryna", "trying to", When::Always },
        { "eating", "nomming on", When::Always },
        { "ate", "nommed", When::Always },
        { "hungry", "super hungry for snackies", When::Always },
        { "drink", "slurp", When::Always },
        { "sleeping", "taking a nappy", When::Always },
        { "tired", "sleepy weepy", When::Always },
        { "sleepy", "super sleepy weepy", When::AfterBe },
        { "sad", "sad and pouty", When::Always },
        { "mad", "grumpy", When::Always },
        { "angry", "super grumpy", When::Always },
        { "happy", "super duper happy", When::AfterBe },
        { "crying", "crying waaaah", When::Always },
        { "scared", "scaredy", When::Always },
        { "scary", "spooky wooky", When::Always },
        { "cat", "kitty", When::Always },
        { "cats", "kitties", When::Always },
        { "dog", "doggy", When::Always },
        { "dogs", "doggies", When::Always },
        { "bunny", "bun bun", When::Always },
        { "fish", "fishy", When::Always },
        { "ears", "earsies", When::Always },
        { "hand", "paw", When::Always },
        { "hands", "paws", When::Always },
        { "feet", "paws", When::Always },
        { "head", "little head", When::Always },
        { "stomach", "tummy", When::Always },
        { "what", "what|whaaat", When::Reply },
        { "wut", "whaaat", When::Always },
        { "wat", "whaaat", When::Always },
        { "why", "why|whyyyy", When::Always },
        { "huh", "nya?", When::Always },
        { "hm", "hmmm~", When::Always },
        { "hmm", "hmmm~", When::Always },
        { "because", "because|'cause", When::Always },
        { "cuz", "because", When::Always },
        { "bc", "because", When::Always },
        { "cos", "because", When::Always },
        { "coz", "because", When::Always },
        { "idk", "Meow doesn't know", When::Always },
        { "ik", "Meow knows", When::Always },
        { "idc", "Meow doesn't care, hmph", When::Always },
        { "idgaf", "Meow doesn't care one bit, hmph", When::Always },
        { "brb", "Meow will be right back", When::Always },
        { "bbl", "Meow will be back later", When::Always },
        { "afk", "taking a nappy", When::Always },
        { "omw", "Meow is on the way", When::Always },
        { "imo", "Meow thinks", When::Always },
        { "imho", "Meow thinks", When::Always },
        { "tbh", "to be honest", When::Always },
        { "ngl", "not gonna lie", When::Always },
        { "fr", "for realsies", When::Always },
        { "frfr", "for realsies", When::Always },
        { "irl", "in real life", When::Always },
        { "rn", "right meow", When::Always },
        { "asap", "super duper fast", When::Always },
        { "jk", "just kiddinggg", When::Always },
        { "nvm", "never mind", When::Always },
        { "nm", "not much", When::Always },
        { "smh", "hmph", When::Always },
        { "ffs", "hmph, come onnn", When::Always },
        { "fml", "waaaah, poor Meow", When::Always },
        { "ofc", "of course", When::Always },
        { "obv", "obviously", When::Always },
        { "prob", "probably", When::Always },
        { "probs", "probably", When::Always },
        { "ppl", "people", When::Always },
        { "tmr", "tomorrow", When::Always },
        { "tmrw", "tomorrow", When::Always },
        { "wyd", "what are you doing", When::Always },
        { "wya", "where are you", When::Always },
        { "wbu", "what about you", When::Always },
        { "hbu", "how about you", When::Always },
        { "hru", "how are you", When::Always },
        { "wym", "what do you mean", When::Always },
        { "wdym", "what do you mean", When::Always },
        { "ikr", "Meow knows, right", When::Always },
        { "u", "you", When::Always },
        { "b4", "before", When::Always },
        { "w8", "wait", When::Always },
        { "l8r", "later", When::Always },
        { "gr8", "super great", When::Always },
        { "m8", "silly", When::Always },
        { "ur", "your", When::Always },
        { "r", "are", When::Always },
        { "y", "why", When::Reply },
        { "n", "and", When::Always },
        { "dont", "don't", When::Always },
        { "cant", "can't", When::Always },
        { "wont", "won't", When::Always },
        { "didnt", "didn't", When::Always },
        { "doesnt", "doesn't", When::Always },
        { "isnt", "isn't", When::Always },
        { "arent", "aren't", When::Always },
        { "wasnt", "wasn't", When::Always },
        { "wouldnt", "wouldn't", When::Always },
        { "couldnt", "couldn't", When::Always },
        { "shouldnt", "shouldn't", When::Always },
        { "havent", "haven't", When::Always },
        { "hasnt", "hasn't", When::Always },
        { "youre", "you're", When::Always },
        { "theyre", "they're", When::Always },
        { "thats", "that's", When::Always },
        { "whats", "what's", When::Always },
        { "wheres", "where's", When::Always },
        { "hes", "he's", When::Always },
        { "shes", "she's", When::Always },
        { "lets", "let's", When::Always },
        { "lemme", "let Meow", When::Always },
        { "gimme", "give Meow", When::Always },
        { "noob", "silly little baka|baka", When::Always },
        { "noobs", "silly little bakas", When::Always },
        { "newbie", "little newbie-chan", When::Always },
        { "bot", "silly robot", When::AfterBe },
        { "bots", "silly robots", When::AfterBe },
        { "idiot", "silly baka", When::Always },
        { "idiots", "silly bakas", When::Always },
        { "idiotic", "super silly", When::Always },
        { "dumb", "silly", When::Always },
        { "dumber", "sillier", When::Always },
        { "dumbest", "silliest", When::Always },
        { "stupid", "silly", When::Always },
        { "moron", "silly baka", When::Always },
        { "morons", "silly bakas", When::Always },
        { "loser", "silly baka", When::Always },
        { "losers", "silly bakas", When::Always },
        { "clown", "silly clown", When::Always },
        { "clowns", "silly clowns", When::Always },
        { "trash", "so not cute", When::AfterBe },
        { "garbage", "so not cute", When::AfterBe },
        { "dogwater", "so not cute", When::Always },
        { "cringe", "super uncute", When::AfterBe },
        { "pathetic", "so uncute", When::AfterBe },
        { "ugly", "not as cute as Meow", When::Always },
        { "annoying", "such a meanie", When::AfterBe },
        { "toxic", "such a meanie", When::AfterBe },
        { "rude", "such a meanie", When::AfterBe },
        { "mean", "such a meanie", When::AfterBe },
        { "weird", "a silly weirdo", When::AfterBe },
        { "weirdo", "silly weirdo", When::Always },
        { "creep", "creepy meanie", When::Always },
        { "coward", "scaredy cat", When::Always },
        { "cowards", "scaredy cats", When::Always },
        { "clueless", "super confused", When::Always },
        { "braindead", "super sleepy in the head", When::Always },
        { "crazy", "cuckoo", When::AfterBe },
        { "hacker", "sneaky cheater baka", When::Always },
        { "hackers", "sneaky cheater bakas", When::Always },
        { "cheater", "sneaky baka", When::Always },
        { "cheaters", "sneaky bakas", When::Always },
        { "liar", "fibber", When::Always },
        { "liars", "fibbers", When::Always },
        { "lying", "telling fibs", When::Always },
        { "scammer", "sneaky meanie", When::Always },
        { "scammers", "sneaky meanies", When::Always },
        { "rat", "sneaky little mousey", When::AfterBe },
        { "simp", "silly simpy", When::Always },
        { "hate", "really really don't like", When::Always },
        { "hates", "really really doesn't like", When::Always },
        { "sucks", "is so not cute", When::Always },
    };

    static constexpr Swap Curses[] = {
        { "fuck", "fwick", When::Always },
        { "fucks", "fwicks", When::Always },
        { "fucked", "fwicked", When::Always },
        { "fucking", "fwicking", When::Always },
        { "fuckin", "fwicking", When::Always },
        { "fkn", "fwicking", When::Always },
        { "fucker", "meanie", When::Always },
        { "fuckers", "meanies", When::Always },
        { "fk", "fwick", When::Always },
        { "fuk", "fwick", When::Always },
        { "fuq", "fwick", When::Always },
        { "phuck", "fwick", When::Always },
        { "fck", "fwick", When::Always },
        { "motherfucker", "big meanie", When::Always },
        { "motherfuckers", "big meanies", When::Always },
        { "mf", "meanie", When::Always },
        { "mfs", "meanies", When::Always },
        { "dumbfuck", "super silly baka", When::Always },
        { "wtf", "what the fwick", When::Always },
        { "wth", "what the heck", When::Always },
        { "shit", "poopie", When::Always },
        { "stfu", "shushies", When::Always },
        { "stf", "shushies", When::Always },
        { "gtfo", "shoo shoo", When::Always },
        { "shits", "poopies", When::Always },
        { "shitty", "so not cute", When::Always },
        { "shitted", "pooped", When::Always },
        { "shitter", "meanie", When::Always },
        { "shitters", "meanies", When::Always },
        { "bullshit", "big fat fibs", When::Always },
        { "bs", "big fat fibs", When::AfterBe },
        { "horseshit", "big fat fibs", When::Always },
        { "dogshit", "super uncute", When::Always },
        { "batshit", "cuckoo", When::Always },
        { "shitshow", "silly mess", When::Always },
        { "crap", "poopie", When::Always },
        { "crappy", "not so cute", When::Always },
        { "ass", "butt", When::Always },
        { "asses", "butts", When::Always },
        { "asshole", "meanie", When::Always },
        { "assholes", "meanies", When::Always },
        { "arse", "butt", When::Always },
        { "arsehole", "meanie", When::Always },
        { "jackass", "silly donkey", When::Always },
        { "dumbass", "silly baka", When::Always },
        { "dumbasses", "silly bakas", When::Always },
        { "badass", "super cool", When::Always },
        { "fatass", "chubby bunny", When::Always },
        { "smartass", "know-it-all", When::Always },
        { "bitch", "baka", When::Always },
        { "biatch", "baka", When::Always },
        { "bitches", "bakas", When::Always },
        { "bitching", "whining", When::Always },
        { "bitchass", "whiny little", When::Always },
        { "damn", "darnies", When::Always },
        { "damned", "darned", When::Always },
        { "damnit", "darnies", When::Always },
        { "dammit", "darnies", When::Always },
        { "goddamn", "darnies", When::Always },
        { "goddamnit", "oh darnies", When::Always },
        { "hell", "heck", When::Always },
        { "bastard", "big meanie", When::Always },
        { "bastards", "big meanies", When::Always },
        { "prick", "meanie", When::Always },
        { "dick", "meanie", When::Always },
        { "dicks", "meanies", When::Always },
        { "dickhead", "meanie", When::Always },
        { "cock", "meanie", When::AfterBe },
        { "cunt", "super meanie", When::Always },
        { "cunts", "super meanies", When::Always },
        { "pussy", "scaredy cat", When::Always },
        { "pussies", "scaredy cats", When::Always },
        { "twat", "meanie", When::Always },
        { "wanker", "silly meanie", When::Always },
        { "douche", "meanie", When::Always },
        { "douchebag", "big meanie", When::Always },
        { "piss", "pee-pee", When::Always },
        { "pissed", "super grumpy", When::Always },
        { "pissing", "making grumpy", When::Always },
        { "slut", "meanie", When::Always },
        { "whore", "meanie", When::Always },
        { "hoe", "meanie", When::AfterBe },
        { "thot", "meanie", When::Always },
        { "retard", "baka", When::Always },
        { "retards", "bakas", When::Always },
        { "retarded", "super silly", When::Always },
        { "screw", "hmph at", When::Always },
        { "bollocks", "nonsense", When::Always },
        { "bloody", "super", When::AtStart },
        { "jfc", "oh my goodness", When::Always },
        { "kys", "go take a nappy", When::Always },
        { "kms", "take a long nappy", When::Always },
    };

    static constexpr Swap Phrases[] = {
        { "good morning", "good mewning", When::Always },
        { "good night", "nighty night", When::Always },
        { "good evening", "good evening, nya~", When::Always },
        { "good afternoon", "good afternyaan", When::Always },
        { "whats up", "what's uppies", When::AtEnd },
        { "what is up", "what's uppies", When::AtEnd },
        { "hows it going", "how is everybody doing, nya", When::AtEnd },
        { "long time no see", "Meow missed you sooo much", When::Always },
        { "welcome back", "welcome back, nya~", When::AtEnd },
        { "nice to meet you", "so nice to meet you, nya~", When::AtEnd },
        { "see you later", "see you later, nya~", When::AtEnd },
        { "see you", "see you soonies", When::AtEnd },
        { "see ya", "see you soonies", When::AtEnd },
        { "cya later", "see you soonies", When::AtEnd },
        { "take care", "take care of your cute self, nya~", When::AtEnd },
        { "sweet dreams", "sweetest dreamies", When::Always },
        { "have a nice day", "have the bestest day ever", When::Always },
        { "have a good day", "have the bestest day ever", When::Always },
        { "happy birthday", "happy purrthday", When::Always },
        { "merry christmas", "meowy christmas", When::Always },
        { "happy new year", "happy mew year", When::Always },
        { "thank you so much", "thankies so so much", When::Always },
        { "thank you", "thankies|arigato", When::Always },
        { "thanks a lot", "thankies a whole lot", When::Always },
        { "no problem", "no problem, nya~", When::AtEnd },
        { "youre welcome", "you're super welcome, nya~", When::AtEnd },
        { "im sorry", "Meow is sowwy", When::Always },
        { "i am sorry", "Meow is sowwy", When::Always },
        { "so sorry", "super duper sowwy", When::Always },
        { "my bad", "oopsie, Meow's bad", When::AtEnd },
        { "my fault", "oopsie, Meow's fault", When::AtEnd },
        { "forgive me", "pwease forgive poor little Meow", When::AtEnd },
        { "oh my god", "kyaaaa~", When::Always },
        { "oh my gosh", "kyaaaa~", When::Always },
        { "oh no", "oh noooo", When::Always },
        { "oh well", "oh wellll, nya", When::Always },
        { "no way", "no wayyy", When::AtEnd },
        { "for real", "for realsies", When::Always },
        { "are you serious", "are you super serious", When::Always },
        { "are you kidding me", "are you teasing Meow", When::AtEnd },
        { "just kidding", "just kiddinggg", When::Always },
        { "of course", "of course, nya", When::AtEnd },
        { "right now", "right meow", When::Always },
        { "hold on", "hold on a teensy second", When::Always },
        { "one sec", "one teensy second", When::Always },
        { "one second", "one teensy second", When::Always },
        { "wait up", "wait for Meow", When::AtEnd },
        { "hurry up", "hurry hurry", When::Always },
        { "lets go", "let's gooooo", When::AtEnd },
        { "lets fucking go", "LET'S GOOOOO", When::AtEnd },
        { "come on", "come onnn, nya", When::Always },
        { "good luck", "good luckies, nya~", When::Always },
        { "good job", "good jobbb, nya~", When::AtEnd },
        { "well played", "well playyyed, nya~", When::AtEnd },
        { "good game", "good game, nya~", When::AtEnd },
        { "nice try", "nice try, silly", When::AtEnd },
        { "too easy", "too easyyy", When::AtEnd },
        { "ez clap", "too easyyy, clap clap", When::Always },
        { "get good", "go practice, silly", When::AtEnd },
        { "git gud", "go practice, silly", When::AtEnd },
        { "get rekt", "bonk bonk, silly", When::Always },
        { "get wrecked", "bonk bonk, silly", When::Always },
        { "skill issue", "skill issue, nya~", When::Always },
        { "cry about it", "go cry to your mommy, nya~", When::Always },
        { "cry more", "waah waah, silly", When::AtEnd },
        { "touch grass", "go touch some grassies", When::Always },
        { "who asked", "Meow didn't ask, hmph", When::AtEnd },
        { "nobody asked", "nobody asked, hmph", When::AtEnd },
        { "no one asked", "nobody asked, hmph", When::AtEnd },
        { "no one cares", "nobody cares, hmph", When::AtEnd },
        { "nobody cares", "nobody cares, hmph", When::AtEnd },
        { "no you", "nuh-uh, you", When::Always },
        { "mad cuz bad", "grumpy because you're so not cute", When::Always },
        { "cope harder", "go get some headpats, silly", When::Always },
        { "stay mad", "stay grumpy, silly", When::AtEnd },
        { "you suck", "you're so not cute", When::Always },
        { "he sucks", "he's so not cute", When::Always },
        { "your mom", "your mommy", When::Always },
        { "your mum", "your mommy", When::Always },
        { "shut up", "shushies", When::Always },
        { "shut it", "shushies", When::AtEnd },
        { "be quiet", "shushies, pwease", When::AtEnd },
        { "go away", "shoo shoo, go away", When::AtEnd },
        { "leave me alone", "stop bothering poor little Meow", When::AtEnd },
        { "stop it", "stop ittt, nya", When::AtEnd },
        { "i give up", "Meow gives up, waaaah", When::AtEnd },
        { "help me", "help poor little Meow", When::AtEnd },
        { "trust me", "trust Meow, Meow is super smart", When::AtEnd },
        { "look at me", "look at how cute Meow is", When::AtEnd },
        { "follow me", "follow Meow, viewer-chan", When::AtEnd },
        { "love you", "love you sooo much", When::AtStart },
        { "miss you", "miss you sooo much", When::AtStart },
        { "i love you", "Meow loves you sooo much", When::Always },
        { "i hate you", "Meow is super duper mad at you", When::Always },
        { "i miss you", "Meow misses you sooo much", When::Always },
        { "i dont care", "Meow doesn't care one bit, hmph", When::AtEnd },
        { "i dont know", "Meow doesn't know", When::AtEnd },
        { "i have no idea", "Meow has no idea, nya", When::Always },
        { "im bored", "Meow is sooo bored, pay attention to Meow", When::AtEnd },
        { "im dead", "Meow is dead, waaaah", When::AtEnd },
        { "im back", "Meow is backkk, did you miss Meow", When::AtEnd },
        { "im the best", "Meow is the bestest ever", When::Always },
        { "im hungry", "Meow needs snackies", When::Always },
        { "going to sleep", "going to take a nappy", When::Always },
        { "go to sleep", "go take a nappy", When::Always },
        { "go to bed", "go take a nappy", When::Always },
        { "be right back", "be right back, don't miss Meow too much", When::AtEnd },
    };

    static constexpr Swap CursePhrases[] = {
        { "what the fuck", "whaaaat the fwick", When::Always },
        { "what the hell", "whaaaat the heck", When::Always },
        { "what the heck", "whaaaat the heck", When::Always },
        { "what the shit", "whaaaat the poopie", When::Always },
        { "who the fuck", "who the fwick", When::Always },
        { "holy shit", "holy fishies", When::Always },
        { "holy fuck", "holy fishies", When::Always },
        { "holy crap", "holy fishies", When::Always },
        { "oh shit", "oh noooo", When::Always },
        { "oh fuck", "oh noooo", When::Always },
        { "fuck you", "hmph, meanie", When::Always },
        { "fuck off", "shoo shoo", When::Always },
        { "piss off", "shoo shoo", When::Always },
        { "screw you", "hmph, meanie", When::Always },
        { "fuck this", "hmph, Meow is done with this", When::AtEnd },
        { "fuck yeah", "yayyyy", When::Always },
        { "fuck yes", "yayyyy", When::Always },
        { "hell yeah", "yayyyy", When::Always },
        { "hell yes", "yayyyy", When::Always },
        { "hell no", "nuh-uh, no way", When::Always },
        { "fuck no", "nuh-uh, no way", When::Always },
        { "as fuck", "super duper much", When::Always },
        { "as shit", "super duper much", When::Always },
        { "as hell", "super duper much", When::Always },
        { "no shit", "well duh, nya", When::Always },
        { "piece of shit", "big meanie", When::Always },
        { "pieces of shit", "big meanies", When::Always },
        { "full of shit", "full of fibs", When::Always },
        { "talking shit", "being a meanie", When::Always },
        { "talk shit", "be a meanie", When::Always },
        { "give a shit", "care one bit", When::Always },
        { "give a fuck", "care one bit", When::Always },
        { "gives a fuck", "cares one bit", When::Always },
        { "son of a bitch", "big meanie", When::Always },
        { "sons of bitches", "big meanies", When::Always },
        { "shut the fuck up", "super duper shushies", When::Always },
        { "shut the hell up", "super duper shushies", When::Always },
        { "get the fuck out", "shoo shoo shoo", When::Always },
        { "go to hell", "go to the naughty corner", When::Always },
        { "kill yourself", "go take a nappy", When::Always },
        { "kill your self", "go take a nappy", When::Always },
        { "hope you die", "hope you trip on a lego", When::Always },
        { "suck my dick", "hmph, so rude", When::Always },
        { "suck my cock", "hmph, so rude", When::Always },
        { "suck a dick", "go eat a lemon", When::Always },
        { "eat shit", "eat a lemon", When::Always },
        { "bad ass", "super cool", When::Always },
        { "dumb ass", "silly baka", When::Always },
        { "dumb bitch", "silly baka", When::Always },
        { "stupid bitch", "silly baka", When::Always },
        { "little bitch", "little baka", When::Always },
        { "bitch ass", "whiny little", When::Always },
        { "lazy ass", "sleepyhead", When::Always },
        { "your ass", "your butt", When::Always },
        { "kick your ass", "bonk you super hard", When::Always },
        { "kicked your ass", "bonked you super hard", When::Always },
        { "motherfucking", "super duper", When::Always },
        { "mother fucker", "big meanie", When::Always },
        { "god damn", "oh darnies", When::Always },
        { "god damnit", "oh darnies", When::Always },
    };

    static constexpr Emoticon Emoticons[] = {
        { ":)", ">w<" },
        { ":-)", ">w<" },
        { "=)", ">w<" },
        { ":D", ">w< !!" },
        { "=D", ">w< !!" },
        { ":(", "T_T" },
        { ":-(", "T_T" },
        { "=(", "T_T" },
        { ":'(", "T_T waaaah" },
        { ";)", ";3 nya~" },
        { ":p", ":3" },
        { ":P", ":3" },
        { "xD", "ehehe~" },
        { "XD", "EHEHE~" },
        { ":o", "O.O" },
        { ":O", "O.O" },
        { ":/", "hmph" },
        { ":|", "-w-" },
        { ">:(", ">.< hmph" },
        { "D:", "O.O noooo" },
        { ":3", ":3" },
        { "<3", "<3 <3" },
        { "</3", "T_T </3" },
        { "^^", "^w^" },
        { "^_^", "^w^" },
        { "-_-", "-w-" },
        { "._.", "._. nya" },
        { "o_o", "O.O" },
        { "O_O", "O.O" },
        { "uwu", "UwU" },
        { "owo", "OwO" },
    };
};
