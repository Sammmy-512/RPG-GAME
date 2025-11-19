
//#include <iostream>
//#include <string>
//#include "character.h"
////Samuel Tedros
////118869247
////stedros@myseneca.ca
////October 12th, 2025

#ifndef SENECA_GUILD_H
#define SENECA_GUILD_H

#include <iostream>     
#include <string>
#include "character.h"

namespace seneca {

    class Guild {
        Character** m_arr{ nullptr };
        std::size_t  m_size{ 0 };
        std::size_t  m_cap{ 0 };
        std::string  m_name{};

        void freeArr();
        void reserve(std::size_t nc);

    public:
        Guild() = default;
        explicit Guild(const char* name);
        Guild(const Guild& other);
        Guild& operator=(const Guild& other);
        Guild(Guild&& other) noexcept;
        Guild& operator=(Guild&& other) noexcept;
        ~Guild();

        void addMember(Character* c);
        void removeMember(const std::string& name);

        Character* operator[](std::size_t idx) const;

        void showMembers() const;
    };

} 
#endif

