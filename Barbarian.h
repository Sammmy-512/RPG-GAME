#ifndef SENECA_BARBARIAN_H
#define SENECA_BARBARIAN_H
#include <iostream>
#include "characterTpl.h"
#include "character.h"
#include "abilities.h"


namespace seneca {
	template <typename T, typename Ability_t, typename Weapon_t>
	class Barbarian : public characterTpl<T>{
		int m_baseDefense{};
		int m_baseAttack{};
		Ability_t m_ability{};
		Weapon_t m_weapon[2]{};
	public:
		Barbarian(const char* name, int healthMax, int baseAttack, int baseDefense, Weapon_t primaryWeapon, Weapon_t secondaryWeapon) : characterTpl<T>(name, healthMax) {
				this->m_weapon[0] = primaryWeapon;
				this->m_weapon[1] = secondaryWeapon;
				m_baseAttack = baseAttack;
				m_baseDefense = baseDefense;
		}
		int getAttackAmnt() const override {
			double pri_weapon_dmg = static_cast<double>(this->m_weapon[0]);
			double sec_weapon_dmg = static_cast<double>(this->m_weapon[1]);
			int attack_amt = static_cast<int>(this->m_baseAttack + (pri_weapon_dmg + sec_weapon_dmg) / 2.0);
			return attack_amt;
		}
		int getDefenseAmnt() const override {
			return this->m_baseDefense;
		}
		Character* clone() const override {
			return new Barbarian<T, Ability_t, Weapon_t>(*this);
		}

		void attack(Character* enemy) override {
			std::cout << this->getName() << " is attacking " << enemy->getName() << "." << std::endl;
			this->m_ability.useAbility(this);
			int dmg = this->getAttackAmnt();
			this->m_ability.transformDamageDealt(dmg);
			std::cout << "    Barbarian deals " << dmg << " melee damage!" << std::endl;
			enemy->takeDamage(dmg);
		}
		void takeDamage(int dmg) override {
			
			std::cout << this->getName() << " is attacked for " << dmg << " damage." << std::endl;
			std::cout << "    Barbarian has a defense of " << m_baseDefense
				      << ". Reducing damage received." << std::endl;

			
			dmg -= m_baseDefense;
			if (dmg < 0) dmg = 0;

		
			this->m_ability.transformDamageReceived(dmg);  

			
			characterTpl<T>::takeDamage(dmg);
		}

	};
	//Samuel Tedros
//118869247
//stedros@myseneca.ca
//October 12th, 2025

}


#endif
