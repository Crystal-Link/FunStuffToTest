#include <iomanip>
#include <iostream>
#include <random>
#include <string>
#include <vector>

using namespace std;

class Character {
 private:
  string name;
  string characterClass;
  int strength;
  int dexterity;
  int intelligence;
  int health;
  int level;

 public:
  Character(const string& n, const string& cls)
      : name(n), characterClass(cls), level(1) {
    rollStats();
    health = 100 + (strength * 2);
  }

  void rollStats() {
    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<> dis(8, 18);

    strength = dis(gen);
    dexterity = dis(gen);
    intelligence = dis(gen);

    // Class bonuses
    if (characterClass == "Warrior") {
      strength += 3;
    } else if (characterClass == "Rogue") {
      dexterity += 3;
    } else if (characterClass == "Mage") {
      intelligence += 3;
    }
  }

  void displayStats() const {
    cout << "\n" << string(40, '=') << endl;
    cout << "CHARACTER SHEET" << endl;
    cout << string(40, '=') << endl;
    cout << "Name: " << name << endl;
    cout << "Class: " << characterClass << endl;
    cout << "Level: " << level << endl;
    cout << string(40, '-') << endl;
    cout << "Health: " << health << endl;
    cout << "Strength: " << strength << endl;
    cout << "Dexterity: " << dexterity << endl;
    cout << "Intelligence: " << intelligence << endl;
    cout << string(40, '=') << endl;
  }

  int calculateAttackPower() const {
    if (characterClass == "Warrior") {
      return strength + (level * 2);
    } else if (characterClass == "Rogue") {
      return dexterity + (level * 2);
    } else if (characterClass == "Mage") {
      return intelligence + (level * 2);
    }
    return 10;
  }

  void levelUp() {
    level++;
    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<> statGain(1, 3);

    int strGain = statGain(gen);
    int dexGain = statGain(gen);
    int intGain = statGain(gen);

    strength += strGain;
    dexterity += dexGain;
    intelligence += intGain;
    health += 20;

    cout << "\nLevel up! You are now level " << level << endl;
    cout << "Stat gains: +" << strGain << " STR, +" << dexGain << " DEX, +"
         << intGain << " INT" << endl;
  }
};

void displayClassInfo() {
  cout << "\nChoose your class:" << endl;
  cout << "1. Warrior - High strength, powerful melee attacks" << endl;
  cout << "2. Rogue - High dexterity, quick and stealthy" << endl;
  cout << "3. Mage - High intelligence, masters of magic" << endl;
}

int main() {
  cout << "Welcome to the RPG Character Creator!" << endl;
  cout << string(50, '=') << endl;

  string name;
  cout << "\nEnter your character's name: ";
  getline(cin, name);

  displayClassInfo();

  int classChoice;
  string characterClass;

  do {
    cout << "\nEnter your choice (1-3): ";
    cin >> classChoice;

    switch (classChoice) {
      case 1:
        characterClass = "Warrior";
        break;
      case 2:
        characterClass = "Rogue";
        break;
      case 3:
        characterClass = "Mage";
        break;
      default:
        cout << "Invalid choice! Please select 1, 2, or 3." << endl;
        continue;
    }
    break;
  } while (true);

  Character player(name, characterClass);
  player.displayStats();

  cout << "\nAttack Power: " << player.calculateAttackPower() << endl;

  char levelUpChoice;
  cout << "\nWould you like to simulate a level up? (y/n): ";
  cin >> levelUpChoice;

  if (levelUpChoice == 'y' || levelUpChoice == 'Y') {
    player.levelUp();
    player.displayStats();
    cout << "\nNew Attack Power: " << player.calculateAttackPower() << endl;
  }

  cout << "\nThanks for creating your character!" << endl;

  return 0;
}