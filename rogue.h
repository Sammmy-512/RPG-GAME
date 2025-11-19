#ifndef SENECA_ROGUE_H
#define SENECA_ROGUE_H
#include <iostream>
#include "characterTpl.h"
#include "character.h"
#include "weapons.h"
#include "abilities.h"

namespace seneca {
	template<typename T, typename FirstAbility_t, typename SecondAbility_t>
	class Rogue: public characterTpl<T> {
		int m_BaseDefense{};
		int m_BaseAttack{};
		FirstAbility_t m_firstAbility{};
		SecondAbility_t m_secondAbility{};
		Dagger m_weapon{};
	public:
		Rogue(const char* name, int healthMax, int baseAttack, int baseDefense): characterTpl<T>(name, healthMax), 
			m_BaseDefense(baseDefense), m_BaseAttack(baseAttack) {}
		int getAttackAmnt() const override {
			return this->m_BaseAttack + static_cast<int>(2 * static_cast<double>(m_weapon));
		}
		int getDefenseAmnt() const override {
			return this->m_BaseDefense;
		}
		Character* clone() const override {
			return new Rogue<T, FirstAbility_t, SecondAbility_t>(*this);
		}
		void attack(Character* enemy) override {
			std::cout << this->getName() << " is attacking " << enemy->getName() << "." << std::endl;
			m_firstAbility.useAbility(this);
			m_secondAbility.useAbility(this);
			int dmg = this->getAttackAmnt();
			m_firstAbility.transformDamageDealt(dmg);
			m_secondAbility.transformDamageDealt(dmg);
			std::cout << "    Rogue deals " << dmg << " melee damage!" << std::endl;
			enemy->takeDamage(dmg);
		}
		void takeDamage(int dmg) override {
			std::cout << this->getName() << " is attacked for " << dmg << " damage." << std::endl;
			std::cout << "    Rogue has a defense of " << this->m_BaseDefense  << ". Reducing damage received." << std::endl;
			int newdam = dmg - this->m_BaseDefense;
			if (newdam < 0) {
				newdam = 0;
			}
			m_firstAbility.transformDamageReceived(newdam);
			m_secondAbility.transformDamageReceived(newdam);
			characterTpl<T>::takeDamage(newdam);
		}
	};
}
//Samuel Tedros
//118869247
//stedros@myseneca.ca
//October 12th, 2025



#endif

