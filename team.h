//Samuel Tedros
//118869247
//stedros@myseneca.ca
//October 12th, 2025
#ifndef SENECA_TEAM_H
#define SENECA_TEAM_H

#include <string>   

namespace seneca {

    class Character;    

    class Team {
        Character** m_arr{ nullptr };
        std::size_t  m_size{ 0 };
        std::size_t  m_cap{ 0 };
        std::string  m_name{};

        void freeAll();
        void reserve(std::size_t nc);

    public:
        Team() = default;

        Team(const char* name);
        Team(const Team& other);
        Team& operator=(const Team& other);
        Team(Team&& other);
        Team& operator=(Team&& other);
        ~Team();                             

        void addMember(const Character* c);
        void removeMember(const std::string& name);

        Character* operator[](std::size_t idx) const;  
        void showMembers() const;                       
    };

} 

#endif



