#ifndef SENECA_ARCHER_H
#define SENECA_ARCHER_H
#include <iostream> 
#include "characterTpl.h"
#include "health.h"

namespace seneca {
	template<typename Weapon_t>
	class Archer : public characterTpl<SuperHealth>{
		int m_BaseDefense{};
		int m_BaseAttack{};
		Weapon_t m_weapon{};
	public:
		Archer(const char* name, int healthMax, int baseAttack, int baseDefense, Weapon_t weapon): m_BaseDefense(baseDefense), 
			m_BaseAttack(baseAttack), m_weapon(weapon),  characterTpl<SuperHealth>(name, healthMax){}
		int getAttackAmnt() const override {
			return static_cast<int>(1.3 * this->m_BaseAttack);
		}
		int getDefenseAmnt() const override {
			return static_cast<int>(1.2 * this->m_BaseDefense);
		}
		Character* clone() const override {
			return new Archer<Weapon_t>(*this);
		}
		void attack(Character* enemy) override {
			std::cout << this->getName() << " is attacking " << enemy->getName() << "." << std::endl;
			int dmg = this->getAttackAmnt();
			
			std::cout << "    Archer deals " << dmg << " ranged damage!" << std::endl;
			enemy->takeDamage(dmg);
		}
		void takeDamage(int dmg) override {
			std::cout << this->getName() << " is attacked for " << dmg << " damage." << std::endl;
			std::cout << "    Archer has a defense of " << this->m_BaseDefense << ". Reducing damage recieved." << std::endl;
			int newdam = dmg - this->m_BaseDefense;
			if (newdam < 0) {
				newdam = 0;
			}
		this->characterTpl<SuperHealth>::takeDamage(newdam);
		}

	};
}

//Samuel Tedros
//118869247
//stedros@myseneca.ca
//October 12th, 2025
#endif
