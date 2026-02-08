#include <iostream>
#include <string>
#include <sstream>

using namespace std;

// functions and classes def

int read_int(const string &prompt, bool required = true);
float getbasedamage(int weapon_type, int material);
float getinitial_damage(int base, int sharpness_level);
float getcritical_damage(bool, float);
float get_armor_reduction(int armor_points, float critical_damage);
float get_enchantment_reduction(int protection_level, float armor_reduction);
float get_resistance_reduction(int resistance_level, float enchantment_reduction);

class weapon;

int read_int(const string &prompt, bool required)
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
        cout << "Invalid input. Please enter a number.\n";
    }
}

int main()
{
    // INPUTS

    cout << "THE ATTACKERS INPUT" << endl;

    int weapon_type = read_int("Choose weapon sword(1),axe(2),pickaxe(3),trident(4):");
    int material = read_int("what was the weapon material wood(1),stone(2),iron(3),gold(4),diamond(5),netherite(6):");
    int sharpness_level = read_int("sharpness 1(1) and goes on:");
    bool isCritical = read_int("was the hit critical yes(1),no(any int):");

    cout << "THE DEFENDER INPUT" << endl;

    int armor_points = read_int("between 0-20:");                                    // for now we assume its just protection and not other type of protection
    int protection_level = read_int("protection Total sum from all 4 pieces, 0–16"); // ignoring the time of resistance
    int resistance_level = read_int("Resistance level:");

    // CALCULATION

    int base_damage = getbasedamage(weapon_type, material);

    float initial_damage = getinitial_damage(base_damage, sharpness_level);

    float critical_damage = getcritical_damage(isCritical, initial_damage);

    cout << "Damage before any Reductions:" << critical_damage << endl;

    float armor_reduction = get_armor_reduction(armor_points, critical_damage);

    float enchantment_reduction = get_enchantment_reduction(protection_level, armor_reduction);

    float resistance_reductionn = get_resistance_reduction(resistance_level, enchantment_reduction);

    cout << "Resistance Reduction: " << resistance_reductionn << endl;

    return 0;
}

float getbasedamage(int weapon_type, int material)
{
    int i = --weapon_type;
    int j = --material;
    // weaponDamage[weapon_type][material]
    int basedamage[4][6] =
        {
            // wood stone iron gold diamond netherite
            {4, 5, 6, 6, 7, 8},   // sword
            {7, 9, 9, 7, 9, 10},  // axe
            {2, 3, 4, 2, 5, 6},   // pickaxe
            {8, 9, 10, 8, 11, 12} // trident
        };
    return basedamage[i][j];
}

float getinitial_damage(int base, int sharpness_level)
{
    return base + (1.25 * sharpness_level);
}

float getcritical_damage(bool critical, float initial_damage)
{
    if (critical == 1)
    {
        return initial_damage * 1.5;
    }
    else
    {
        return initial_damage;
    }
}

float get_armor_reduction(int armor_points, float critical_damage)
{
    // formula is 4*armor_points/(100+4*armor_points)
    return critical_damage * (1 - (armor_points * 0.04));
}

float get_enchantment_reduction(int protection_level, float armor_reduction)
{
    // formula is 4*protection_level/(100+4*protection_level)
    return armor_reduction * (1 - (protection_level * 0.04));
}

float get_resistance_reduction(int resistance_level, float enchantment_reduction)
{
    // formula is 20*resistance_level/(100+20*resistance_level)
    return enchantment_reduction * (1 - (resistance_level * 0.2));
}

class player
{
};

class weapon
{
public:
    enum w_type
    {
        sword,
        axe,
        pickaxe,
        trident
    };
    enum material
    {
        wood,
        stone,
        iron,
        diamond,
        netherite
    };
};
