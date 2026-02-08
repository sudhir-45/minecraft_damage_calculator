#include <iostream>
#include <string>
#include <sstream>

using namespace std;

class utils
{
public:
    static int read_int(const string &prompt, bool required = true)
    {
        string line;
        while (true)
        {
            cout << prompt;
            if (!getline(cin, line))
                return 0;
            if (line.empty() && !required)
                return 0;

            istringstream iss(line);
            int val;
            if (iss >> val)
                return val;
            cout << "Invalid input. Please enter corret details!.\n";
        }
    }
    static int read_int(const string &prompt, int minVal, int maxVal)
    {
        string line;
        int val;

        while (true)
        {
            cout << prompt;
            getline(cin, line);

            istringstream iss(line);
            if (iss >> val && val >= minVal && val <= maxVal)
                return val;

            cout << "Invalid input. Try again.\n";
        }
    }
};

class getdata
{
public:
    int weapon_type;
    int material;
    int sharpness_level;
    bool isCritical;

    int armor_points;
    int protection_level;
    int resistance_level;

    void print_questions()
    {
        cout << "\nTHE ATTACKERS INPUT\n";

        weapon_type = utils::read_int("Choose weapon sword(1), axe(2), pickaxe(3), trident(4): ", 1, 4);
        material = utils::read_int("Weapon material wood(1)–netherite(6): ", 1, 6);
        sharpness_level = utils::read_int("Sharpness level (0-5): ", 0, 5);
        isCritical = utils::read_int("Was the hit critical? yes(1), no(0): ", 0, 1);

        cout << "\nTHE DEFENDER INPUT\n";

        armor_points = utils::read_int("Armor points (0-20): ", 0, 20);
        protection_level = utils::read_int("Protection level (0-16): ", 0, 16);
        resistance_level = utils::read_int("Resistance level (0-5): ", 0, 5);
    }

    void print_data()
    {
        cout << "\nPrinting Data!" << endl;
        cout << "weapon_type:" << weapon_type << endl;
        cout << "Material: " << material << endl;
        cout << "Sharpness_level: " << sharpness_level << endl;
        cout << "IsCritical: " << isCritical << endl;
        cout << "Armor_Points: " << armor_points << endl;
        cout << "Protection_level: " << protection_level << endl;
        cout << "Resistance_level: " << resistance_level << endl;
    }
};

class damageCal
{
public:
    float getbasedamage(int weapon_type, int material);
    float getinitial_damage(int base, int sharpness_level);
    float getcritical_damage(bool, float);
    float get_armor_reduction(int armor_points, float critical_damage);
    float get_enchantment_reduction(int protection_level, float armor_reduction);
    float get_resistance_reduction(int resistance_level, float enchantment_reduction);
};

int main()
{
    getdata player;

    player.print_questions();
    player.print_data();

    return 0;
}