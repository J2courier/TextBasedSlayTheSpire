#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>
#include <limits>

using namespace std;

// ============================================================
//  CARD HIERARCHY
// ============================================================
class Card {
protected:
    string name;
    int value;
    int tier;
public:
    Card(string n, int v, int t) : name(n), value(v), tier(t) {}
    virtual ~Card() {}

    string getName() const  { return name; }
    int    getValue() const { return value; }
    int    getTier()  const { return tier; }

    void setName (string n) { name  = n; }
    void setValue(int v)    { value = v; }
    void setTier (int t)    { tier  = t; }

    virtual string getType() const = 0;
    void display() const {
        cout << "      [" << getType() << "] " << name
             << "  (+" << value << " " << getType() << ")" << endl;
    }
};

class AttackCard : public Card {
public:
    AttackCard(string n, int v, int t) : Card(n, v, t) {}
    string getType() const override { return "ATK"; }
};
class BlockCard : public Card {
public:
    BlockCard(string n, int v, int t) : Card(n, v, t) {}
    string getType() const override { return "BLK"; }
};
class HealCard : public Card {
public:
    HealCard(string n, int v, int t) : Card(n, v, t) {}
    string getType() const override { return "HEAL"; }
};


// ============================================================
//  MONSTER HIERARCHY
// ============================================================
class Monster {
protected:
    string name;
    int maxHp, currentHp;
    int baseAttack;
    int level;
public:
    Monster(string n, int hp, int atk, int lvl)
        : name(n), maxHp(hp), currentHp(hp), baseAttack(atk), level(lvl) {}
    virtual ~Monster() {}

    string getName()  const { return name; }
    int    getHp()    const { return currentHp; }
    int    getMaxHp() const { return maxHp; }
    int    getLevel() const { return level; }
    bool   isDefeated() const { return currentHp <= 0; }

    void takeDamage(int dmg) {
        currentHp -= dmg;
        if (currentHp < 0) currentHp = 0;
    }
    virtual int attackRoll() = 0;

    void displayHp() const {
        cout << "  " << name << " HP: " << currentHp
             << " / " << maxHp << endl;
    }
};

class NormalMonster : public Monster {
public:
    NormalMonster(string n, int hp, int atk, int lvl) : Monster(n, hp, atk, lvl) {}
    int attackRoll() override {
        int roll = baseAttack + (rand() % 7) - 3;
        return (roll < 1) ? 1 : roll;
    }
};

class Boss : public Monster {
    int randomBonus;
public:
    Boss(string n, int hp, int atk, int rndBonus, int lvl)
        : Monster(n, hp, atk, lvl), randomBonus(rndBonus) {}
    int attackRoll() override {
        return baseAttack + (rand() % (randomBonus + 1));
    }
};


// ============================================================
//  CHARACTER HIERARCHY
// ============================================================
class Character {
protected:
    string name;
    int maxHp, currentHp;
    int block;
    AttackCard* atkCard;
    BlockCard*  blkCard;
    HealCard*   healCard;
public:
    Character(string n, int hp)
        : name(n), maxHp(hp), currentHp(hp), block(0),
          atkCard(nullptr), blkCard(nullptr), healCard(nullptr) {}
    virtual ~Character() {
        delete atkCard; delete blkCard; delete healCard;
    }

    string getName() const { return name; }
    int getHp()    const { return currentHp; }
    int getMaxHp() const { return maxHp; }
    int getBlock() const { return block; }
    bool isAlive() const { return currentHp > 0; }
    bool hpFull()  const { return currentHp == maxHp; }

    void setMaxHp(int hp) {
        maxHp = hp;
        if (currentHp > maxHp) currentHp = maxHp;
    }

    // ---- Card getters (for display) ----
    AttackCard* getAtkCard()  const { return atkCard; }
    BlockCard*  getBlkCard()  const { return blkCard; }
    HealCard*   getHealCard() const { return healCard; }

    // ---- Actions ----
    void performAttack(Monster& m) {
        int dmg = atkCard->getValue();
        m.takeDamage(dmg);
        cout << "\n  >> " << name << " has used attack card ["
             << atkCard->getName() << "]!" << endl;
        cout << "     " << m.getName() << " received "
             << dmg << " damage!" << endl;
    }

    void performBlock() {
        int b = blkCard->getValue();
        block += b;
        cout << "\n  >> " << name << " has used block card ["
             << blkCard->getName() << "]!" << endl;
        cout << "     Gained " << b << " block. (Total block: "
             << block << ")" << endl;
    }

    // returns true if heal succeeded, false if HP was full
    bool performHeal() {
        if (hpFull()) {
            cout << "\n  >> Can't use heal card, HP is full!" << endl;
            return false;
        }
        int amt = healCard->getValue();
        currentHp += amt;
        if (currentHp > maxHp) currentHp = maxHp;
        cout << "\n  >> " << name << " has used heal card ["
             << healCard->getName() << "]!" << endl;
        cout << "     Healed " << amt << " HP. (Current HP: "
             << currentHp << "/" << maxHp << ")" << endl;
        return true;
    }

    void takeDamage(int dmg) {
        int blocked = (dmg < block) ? dmg : block;
        block -= blocked;
        int real = dmg - blocked;
        currentHp -= real;
        if (currentHp < 0) currentHp = 0;
        cout << "  << " << name << " took " << real << " damage";
        if (blocked > 0) cout << " (blocked " << blocked << ")";
        cout << ". HP: " << currentHp << "/" << maxHp << endl;
    }

    void resetBlock() { block = 0; }

    virtual void displayStats() const {
        cout << "\n  ========= " << name << " Stats ============================" << endl;
        cout << "  HP    : " << currentHp << " / " << maxHp << endl;
        cout << "  Cards :" << endl;
        atkCard->display();
        blkCard->display();
        healCard->display();
        cout << "\n  ======================================================\n" << endl;
    }

    virtual void upgradeCardsToTier(int tier) = 0;
};


// ============================================================
//  CONCRETE CHARACTERS
// ============================================================
class Ironclad : public Character {
public:
    Ironclad() : Character("Ironclad", 150) {
        atkCard  = new AttackCard("Strike",      15, 1);
        blkCard  = new BlockCard ("Defend",       5, 1);
        healCard = new HealCard  ("Grasp",        9, 1);
    }
    void upgradeCardsToTier(int tier) override {
        if (tier == 2) {
            atkCard->setName("Bash");        atkCard->setValue(30);
            blkCard->setValue(15);           healCard->setValue(12);
            setMaxHp(175);
        } else if (tier == 3) {
            atkCard->setName("Deadly Bash"); atkCard->setValue(75);
            blkCard->setValue(25);           healCard->setValue(18);
            setMaxHp(200);
        } else if (tier == 4) {
            atkCard->setName("Mighty Bash"); atkCard->setValue(100);
            blkCard->setValue(35);           healCard->setValue(25);
        }
        atkCard->setTier(tier); blkCard->setTier(tier); healCard->setTier(tier);
    }
};

class Silent : public Character {
public:
    Silent() : Character("Silent", 100) {
        atkCard  = new AttackCard("Venom",        25, 1);
        blkCard  = new BlockCard ("Defend",        5, 1);
        healCard = new HealCard  ("Grasp",        10, 1);
    }
    void upgradeCardsToTier(int tier) override {
        if (tier == 2) {
            atkCard->setName("Venom+");      atkCard->setValue(40);
            blkCard->setValue(15);           healCard->setValue(14);
            setMaxHp(125);
        } else if (tier == 3) {
            atkCard->setName("Deadly Venom"); atkCard->setValue(95);
            blkCard->setValue(25);           healCard->setValue(20);
            setMaxHp(150);
        } else if (tier == 4) {
            atkCard->setName("Fatal Venom"); atkCard->setValue(125);
            blkCard->setValue(35);           healCard->setValue(28);
        }
        atkCard->setTier(tier); blkCard->setTier(tier); healCard->setTier(tier);
    }
};

class Defect : public Character {
public:
    Defect() : Character("Defect", 150) {
        atkCard  = new AttackCard("Zap",          15, 1);
        blkCard  = new BlockCard ("Defend",       10, 1);
        healCard = new HealCard  ("Grasp",         9, 1);
    }
    void upgradeCardsToTier(int tier) override {
        if (tier == 2) {
            atkCard->setName("Zap A");     atkCard->setValue(30);
            blkCard->setValue(20);         healCard->setValue(12);
            setMaxHp(175);
        } else if (tier == 3) {
            atkCard->setName("Zap S");     atkCard->setValue(75);
            blkCard->setValue(30);         healCard->setValue(18);
            setMaxHp(200);
        } else if (tier == 4) {
            atkCard->setName("Zap Omega"); atkCard->setValue(100);
            blkCard->setValue(40);         healCard->setValue(25);
        }
        atkCard->setTier(tier); blkCard->setTier(tier); healCard->setTier(tier);
    }
};

class Watcher : public Character {
public:
    Watcher() : Character("Watcher", 120) {
        atkCard  = new AttackCard("Erupt",        25, 1);
        blkCard  = new BlockCard ("Defend",        5, 1);
        healCard = new HealCard  ("Grasp",        10, 1);
    }
    void upgradeCardsToTier(int tier) override {
        if (tier == 2) {
            atkCard->setName("Eruption");  atkCard->setValue(40);
            blkCard->setValue(15);         healCard->setValue(15);
            setMaxHp(135);
        } else if (tier == 3) {
            atkCard->setName("Blast");     atkCard->setValue(95);
            blkCard->setValue(20);         healCard->setValue(20);
            setMaxHp(175);
        } else if (tier == 4) {
            atkCard->setName("Devastation"); atkCard->setValue(125);
            blkCard->setValue(30);           healCard->setValue(28);
        }
        atkCard->setTier(tier); blkCard->setTier(tier); healCard->setTier(tier);
    }
};


// ============================================================
//  GAME
// ============================================================
class Game {
    Character* player;
    int currentLevel;
    bool inMenu;

    void clearScreen() {
        cout << "\033[2J\033[H";
        cout.flush();
    }

    int getMenuChoice(int max) {
        int choice;
        while (true) {
            cout << "  >> Your choice (1-" << max << "): ";

            if (cin >> choice && choice >= 1 && choice <= max) {
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "  =====================================================\n";

                return choice;
            }
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "  [!] Invalid input. Try again.\n";
        }
    }

    // ---------- monster factories ----------
    Monster* createNormalMonster(int level) {
        int hp  = 100 + 5 * (level - 1);
        int atk = 10  + 2 * (level - 1);
        string name;
        switch (level) {
            case 1:  name = "Small Slime";              break;
            case 2:  name = "Small Jaw Worm";           break;
            case 3:  name = "Small Gremlin";            break;
            case 4:  name = "Medium Sized Slime";       break;
            case 6:  name = "Jaw Worm";                 break;
            case 7:  name = "Fat Gremlin";              break;
            case 8:  name = "Fat Jaw Worm";             break;
            case 9:  name = "Medium Sized Jaw Worm";    break;
            case 11: name = "Parasite";                 break;
            case 12: name = "Fungi Beast";              break;
            case 13: name = "Snake Plant";              break;
            case 14: name = "Sneaky Gremlin";           break;
            case 16: name = "Spiked Growth Worm";       break;
            case 17: name = "Darkling";                 break;
            case 18: name = "The Maw";                  break;
            case 19: name = "Transient";                break;
            default: name = "Unknown Monster";
        }
        return new NormalMonster(name, hp, atk, level);
    }

    Monster* createBoss(int level) {
        switch (level) {
            case 5:  return new Boss("Huge Slime",      300, 20, 15, 5);
            case 10: return new Boss("Mad Gremlin",     400, 30, 20, 10);
            case 15: return new Boss("Giant Jaw Worm",  500, 40, 25, 15);
            case 20: return new Boss("The Spire",       600, 40, 35, 20);
            default: return new Boss("Unknown Boss",    100, 10, 5,  level);
        }
    }

    Monster* createMonsterForLevel(int level) {
        if (level == 5 || level == 10 || level == 15 || level == 20)
            return createBoss(level);
        return createNormalMonster(level);
    }

    // ---------- character selection ----------
    void showCharacterSelection() {
        clearScreen();
        cout << "\n  ============ SELECT YOUR CHARACTER ==============\n";
        cout << "  \n  1) Ironclad  - High HP, std dmg, good block, low heal\n";
        cout << "  2) Silent    - Low HP,  high dmg, std block,  high heal\n";
        cout << "  3) Defect    - High HP, std dmg, high block,  low heal\n";
        cout << "  4) Watcher   - Low HP,  high dmg, less block, high heal\n";
        cout << "  \n  ===================================================\n";

        int choice = getMenuChoice(4);
        delete player;
        switch (choice) {
            case 1: player = new Ironclad(); break;
            case 2: player = new Silent();   break;
            case 3: player = new Defect();   break;
            case 4: player = new Watcher();  break;
        }
        player->displayStats();

        cout << "  1) Start Journey\n";
        cout << "  2) Select New Character\n";
        int act = getMenuChoice(2);
        if (act == 2) showCharacterSelection();
    }

    // ---------- Display cards for selection ----------
    void showCardMenu() {
        cout << "  Choose a card to play:\n";
        cout << "    1) Attack -> ";
        player->getAtkCard()->display();
        cout << "    2) Block  -> ";
        player->getBlkCard()->display();
        cout << "    3) Heal   -> ";
        player->getHealCard()->display();
    }

    // ---------- Combat ----------
    // Returns true if the player is still alive after the battle.
    void playPlayerTurn(Monster* enemy) {
        int actionsLeft = 3;
        cout << "\n  >>> YOUR TURN \n";
        cout << "  You may play 3 cards this turn.\n";

        while (actionsLeft > 0 && player->isAlive() && !enemy->isDefeated()) {
            cout << "\n  --------- Battle Info -------------------";
            cout << "\n  [Actions left: " << actionsLeft << "]\n";
            cout << "  " << player->getName() << " HP: "
                 << player->getHp() << "/" << player->getMaxHp()
                 << "  |  Block: " << player->getBlock() << endl;
            enemy->displayHp();
            cout << "  ------------------------------------------\n";
            showCardMenu();


            int choice = getMenuChoice(3);

            if (choice == 1) {
                player->performAttack(*enemy);
                actionsLeft--;
            } else if (choice == 2) {
                player->performBlock();
                actionsLeft--;
            } else {
                bool ok = player->performHeal();
                if (ok) actionsLeft--;
                // If heal failed (HP full), do NOT decrement - player picks again
            }
        }
    }

    void playEnemyTurn(Monster* enemy) {
        // clearScreen();
        if (!enemy || enemy->isDefeated() || !player->isAlive()) return;
        int dmg = enemy->attackRoll();
        cout << "\n  ---------- ENEMY TURN ----------\n";
        cout << "  " << enemy->getName() << " attacks for "
             << dmg << " damage!\n";
        player->takeDamage(dmg);
    }

    bool runBattle(Monster* enemy) {
        while (player->isAlive() && !enemy->isDefeated()) {
            player->resetBlock();
            playPlayerTurn(enemy);
            if (enemy->isDefeated()) break;
            playEnemyTurn(enemy);
            if (!player->isAlive()) {
                cout << "\n  << You have been defeated... >>\n";
                return false;
            }
        }
        return true;
    }

    // ---------- Journey ----------
    void startJourney() {
        currentLevel = 1;
        clearScreen();
        cout << "\n  ======= YOUR JOURNEY BEGINS =======\n";

        while (currentLevel <= 20) {
            int stage = (currentLevel <= 10) ? 1 : 2;
            Monster* enemy = createMonsterForLevel(currentLevel);
            string enemyName = enemy->getName();   // save before delete

            cout << "\n  << Stage " << stage << ": Level " << currentLevel
                 << " - [" << enemyName << "] has appeared! >>\n";
            enemy->displayHp();

            bool won = runBattle(enemy);
            delete enemy;

            if (!won) {
                cout << "\n  1) Return to Main Menu\n";
                getMenuChoice(1);
                inMenu = true;
                return;
            }

            cout << "\n  << You have defeated [" << enemyName << "]! >>\n";

            if (currentLevel == 3) {
                clearScreen();
                cout << "  >> Your cards have been upgraded to Tier 2! <<\n";
                player->upgradeCardsToTier(2);
            } else if (currentLevel == 9) {
                clearScreen();
                cout << "  >> Your cards have been upgraded to Tier 3! <<\n";
                player->upgradeCardsToTier(3);
            } else if (currentLevel == 12) {
                clearScreen();
                cout << "  >> Your cards have been upgraded to Tier 4! <<\n";
                player->upgradeCardsToTier(4);
            }

            if (currentLevel == 10) {
                cout << "\n  << You have conquered Stage 1! "
                     << "Stage 2 begins... >>\n";
            }

            if (currentLevel == 20) {
                cout << "\n\n  << << <<  YOU HAVE SLAYED THE SPIRE!  >> >> >>\n";
                cout << "  Congratulations, champion!\n\n";
                return;
            }

            cout << "\n  1) Continue\n";
            cout << "  2) Back to Main Menu\n";
            int act = getMenuChoice(2);
            if (act == 2) { inMenu = true; return; }

            currentLevel++;
        }
    }

public:
    Game() : player(nullptr), currentLevel(1), inMenu(true) {
        srand(static_cast<unsigned>(time(nullptr)));
    }
    ~Game() { delete player; }

    void run() {
        while (true) {
            // cout << "______________________________________________________________" ;
            clearScreen();
            cout << "\n\n <<--------------- SLAY THE SPIRE --------------->> \n";
            // cout << "______________________________________________________________" << endl;
            cout << "  \n  1) Start Game\n";
            cout << "  2) Exit\n";
            int m = getMenuChoice(2);
            if (m == 2) {
                cout << "  Thanks for playing!\n";
                return;
            }
            inMenu = false;
            showCharacterSelection();
            startJourney();
        }
    }
};


// ============================================================
//  MAIN
// ============================================================
int main() {
    Game game;
    game.run();
    return 0;
}