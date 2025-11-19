#ifndef SENECA_CHARACTER_TPL_H
#define SENECA_CHARACTER_TPL_H
#include <iostream>
#include "character.h"
//Samuel Tedros
//118869247
//stedros@myseneca.ca
//October 12th, 2025
namespace seneca {
	template <typename T>
	class characterTpl : public Character {
		int m_healthMax{};
		T m_health{};
	public:
		characterTpl(const char* name, const int maxhealth) : Character(name), m_healthMax(maxhealth) {
			this->m_health = maxhealth;
		}
		void takeDamage(int dmg) override {
			this->m_health -= dmg;
			if (this->m_health == 0) {
				std::cout << Character::getName() << " has been defeated!" << std::endl;
			}
			else {
				std::cout << "    " << Character::getName() << " took " << dmg << " damage, " << this->m_health << " health reamaining." << std::endl;
			}
		}
		int getHealth() const override {
			return static_cast<int>(this->m_health);
			
		}
		int getHealthMax() const override {
			return static_cast<int>(this->m_healthMax);
		}
		void setHealth(int health) override {
			this->m_health = health;
		}
		void setHealthMax(int health) override {
			this->m_health = health;
			this->m_healthMax = health;
		}
	};
}



#endif

