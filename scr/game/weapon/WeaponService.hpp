#ifndef SPACE_ADVENTURE_WEAPONSERVICE_HPP
#define SPACE_ADVENTURE_WEAPONSERVICE_HPP

#include <string>
#include <unordered_map>

class WeaponService {
private:
    inline static const std::unordered_map<std::string, float> attack_interval = {
        {"basic", 0.2f}, {"plasma", 0.8f},
        {"rocket", 0.6f}, {"laser", 0.4f}
    };

public:
    WeaponService() = delete;
    ~WeaponService() = delete;

    static float get_attack_interval_by_type(const std::string& weapon_type) {
        auto it = attack_interval.find(weapon_type);
        if (it != attack_interval.end()) {
            return it->second;
        }
        return 1.0f;
    }
};

#endif //SPACE_ADVENTURE_WEAPONSERVICE_HPP