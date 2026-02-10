#include <iostream>
#include <string>
#include <sstream>
#include <algorithm> // For min, max

using namespace std;

// --- Namespace for Input Utilities ---
// Keeps helper functions organized and separate from core logic
namespace InputUtils {
    // Reads an integer from the user, handles invalid input gracefully
    int read_int(const string& prompt, bool required = true) {
        string line;
        while (true) {
            cout << prompt;
            if (!getline(cin, line)) return 0;
            if (line.empty() && !required) return 0;

            istringstream iss(line);
            int val;
            if (iss >> val) return val;
            cout << "Invalid input. Please enter a number.\n";
        }
    }

    // Overload: Reads an integer within a specific range
    int read_int(const string& prompt, int minVal, int maxVal) {
        string line;
        int val;
        while (true) {
            cout << prompt;
            if (!getline(cin, line)) continue;

            istringstream iss(line);
            if (iss >> val && val >= minVal && val <= maxVal)
                return val;

            cout << "Invalid input. Please enter a number between " << minVal << " and " << maxVal << ".\n";
        }
    }
}

// --- Data Structure ---
// Holds raw data about the combat scenario. decoupled from logic.
struct CombatData {
    int weapon_type = 0;   // 1: Sword, 2: Axe, 3: Pickaxe
    int material_type = 0; // 1: Wood ... 6: Netherite
    int sharpness = 0;
    bool is_critical = false;

    int armor_points = 0;
    int protection_level = 0;
    int resistance_level = 0;
};

// --- Calculation Logic ---
// Pure logic class. No side effects (doesn't change the data passed to it).
class DamageCalculator {
public:
    static float calculate_final_damage(const CombatData& data) {
        // 1. Base Damage
        float damage = get_base_damage(data.weapon_type, data.material_type);

        // 2. Sharpness (Bedrock: 1.25 per level)
        damage += (1.25f * data.sharpness);

        // 3. Critical Hit (1.5x multiplier)
        if (data.is_critical) {
            damage *= 1.5f;
        }

        // 4. Armor Reduction (4% per armor point)
        // Cap calculation at relevant max if needed, usually armor maxes at 20 or 30 with attributes
        float armor_reduction = min(20, data.armor_points) * 0.04f;
        damage *= (1.0f - armor_reduction);

        // 5. Enchantment Protection (4% per level, max 80% usually, here linear)
        float protection_reduction = min(20, data.protection_level) * 0.04f;
        damage *= (1.0f - protection_reduction);

        // 6. Resistance Effect (20% per level)
        float resistance_reduction = min(5, data.resistance_level) * 0.20f;
        damage *= (1.0f - resistance_reduction);

        // Ensure damage is non-negative
        return max(0.0f, damage);
    }

private:
    static float get_base_damage(int weapon_type, int material_idx) {
        // Adjust 1-based input to 0-based index
        int w_idx = weapon_type - 1;
        int m_idx = material_idx - 1;

        // Safety check
        if (w_idx < 0 || w_idx > 2 || m_idx < 0 || m_idx > 5) return 1.0f;

        // Damage Table
        // Materials: Wood(0), Stone(1), Iron(2), Gold(3), Diamond(4), Netherite(5)
        // Note: Preserving values from original code, though Gold is often weaker in vanilla.
        float damage_table[3][6] = {
            {4, 5, 6, 6, 7, 8},  // Sword
            {7, 9, 9, 7, 9, 10}, // Axe
            {2, 3, 4, 2, 5, 6}   // Pickaxe
        };

        return damage_table[w_idx][m_idx];
    }
};

// --- Main Program Flow ---
void collect_inputs(CombatData& data) {
    cout << "\n=== ATTACKER DETAILS ===\n";
    data.weapon_type = InputUtils::read_int("Weapon Type -> Sword(1), Axe(2), Pickaxe(3): ", 1, 3);
    data.material_type = InputUtils::read_int("Material -> Wood(1), Stone(2), Iron(3), Gold(4), Diamond(5), Netherite(6): ", 1, 6);
    data.sharpness = InputUtils::read_int("Sharpness Level (0-5): ", 0, 5);
    data.is_critical = InputUtils::read_int("Critical Hit? Yes(1), No(0): ", 0, 1);

    cout << "\n=== DEFENDER DETAILS ===\n";
    data.armor_points = InputUtils::read_int("Armor Points (0-20): ", 0, 20);
    data.protection_level = InputUtils::read_int("Protection Level (0-20): ", 0, 20);
    data.resistance_level = InputUtils::read_int("Resistance Level (0-5): ", 0, 5);
}

int main() {
    CombatData data;
    
    // 1. Get user input
    collect_inputs(data);

    // 2. Perform calculation
    float final_damage = DamageCalculator::calculate_final_damage(data);

    // 3. Display results
    cout << "\n================ RESULTS ================\n";
    cout << "Final Damage Dealt: " << final_damage << endl;
    
    float remaining_health = max(0.0f, 20.0f - final_damage);
    cout << "Target Health Remaining: " << remaining_health << " / 20" << endl;

    return 0;
}
