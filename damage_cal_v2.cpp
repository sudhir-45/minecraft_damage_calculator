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
    friend class damageCal;
    int weapon_type = 0;
    int material = 0;
    int sharpness_level = 0;
    bool isCritical = 0;

    int armor_points = 0;
    int protection_level = 0;
    int resistance_level = 0;

    void print_questions()
    {
        cout << "\nTHE ATTACKERS INPUT\n";

        weapon_type = utils::read_int("Choose weapon sword(1), axe(2), pickaxe(3): ", 1, 3);
        material = utils::read_int("Weapon material wood(1)–netherite(6): ", 1, 6);
        sharpness_level = utils::read_int("Sharpness level (0-5): ", 0, 5);
        isCritical = utils::read_int("Was the hit critical? yes(1), no(0): ", 0, 1);

        cout << "\nTHE DEFENDER INPUT\n";

        armor_points = utils::read_int("Armor points (0-20): ", 0, 20);
        protection_level = utils::read_int("Protection level (0-16): ", 0, 16);
        resistance_level = utils::read_int("Resistance level (0-5): ", 0, 5);
    }
};
class damageCal
{
public:
    int basedamge = 0;
    float sharpness_damage = 0;
    float isCritical_damage = 0;
    float armor_reduction = 0;
    float enchantment_reduction = 0;
    float resistance_reductionn = 0;
    float final_damage = 0;

    void getbasedamage(getdata &player)
    {
        int i = player.weapon_type - 1;
        int j = player.material - 1;
        int basedamage_a[3][6] =
            {
                // wood stone iron gold diamond netherite
                {4, 5, 6, 6, 7, 8},  // sword
                {7, 9, 9, 7, 9, 10}, // axe
                {2, 3, 4, 2, 5, 6},  // pickaxe
            };
        basedamge = basedamage_a[i][j];
    }
    void get_sharpness_damage(getdata &player)
    {
        sharpness_damage = basedamge + (1.25 * player.sharpness_level);
    }
    void get_critical_damage(getdata &player)
    {
        if (player.isCritical == 1)
        {
            final_damage = sharpness_damage * 1.5;
        }
        else
        {
            final_damage = sharpness_damage;
        }
    }
    void get_armor_reduction(getdata &player){
        final_damage = final_damage * (1.0 - (player.armor_points * 0.04));
    }
    void get_enchantment_reduction(getdata &player){
        final_damage = final_damage * (1.0 - (player.protection_level * 0.04));
    }
    void get_resistance_reduction(getdata &player){
        final_damage = final_damage * (1.0 - (player.resistance_level * 0.2));
    }
};

int main()
{
    getdata player;
    damageCal calculate;

    //calculate.test(player);
    player.print_questions();
    calculate.getbasedamage(player);
    calculate.get_sharpness_damage(player);
    calculate.get_critical_damage(player);
    calculate.get_armor_reduction(player);
    calculate.get_enchantment_reduction(player);
    calculate.get_resistance_reduction(player);

    cout << "\nFinal Damage: " << calculate.final_damage << endl;

    cout<<"Player health after damage: "<<int(20 - calculate.final_damage)<<endl;

    return 0;
}