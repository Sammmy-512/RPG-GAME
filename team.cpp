#include "team.h"
#include "character.h"
#include <iostream>

namespace seneca {

    void Team::freeAll() {
        for (std::size_t i = 0; i < m_size; ++i) {
            delete m_arr[i];
        }
        delete[] m_arr;
        m_arr = nullptr;
        m_size = m_cap = 0;
    }

    void Team::reserve(std::size_t nc) {
        if (nc <= m_cap) return;
        Character** tmp = new Character * [nc] {};
        for (std::size_t i = 0; i < m_size; ++i) tmp[i] = m_arr[i];
        delete[] m_arr;
        m_arr = tmp;
        m_cap = nc;
    }

    Team::Team(const char* name) : m_name(name ? name : "") {}

    Team::Team(const Team& other) : m_name(other.m_name) {
        reserve(other.m_size);
        for (std::size_t i = 0; i < other.m_size; ++i)
            m_arr[i] = other.m_arr[i]->clone();
        m_size = other.m_size;
    }

    Team& Team::operator=(const Team& other) {
        if (this != &other) {
            freeAll();
            m_name = other.m_name;
            reserve(other.m_size);
            for (std::size_t i = 0; i < other.m_size; ++i)
                m_arr[i] = other.m_arr[i]->clone();
            m_size = other.m_size;
        }
        return *this;
    }

    Team::Team(Team&& other)
        : m_arr(other.m_arr), m_size(other.m_size), m_cap(other.m_cap), m_name(std::move(other.m_name)) {
        other.m_arr = nullptr; other.m_size = other.m_cap = 0;
    }

    Team& Team::operator=(Team&& other) {
        if (this != &other) {
            freeAll();
            m_arr = other.m_arr; m_size = other.m_size; m_cap = other.m_cap;
            m_name = std::move(other.m_name);
            other.m_arr = nullptr; other.m_size = other.m_cap = 0;
        }
        return *this;
    }

    Team::~Team() {
        freeAll();
    }

    void Team::addMember(const Character* c) {
        if (!c) return;
        const std::string& nm = c->getName();
        for (std::size_t i = 0; i < m_size; ++i) {
            if (m_arr[i]->getName() == nm) return;
        }
        if (m_size == m_cap) reserve(m_cap ? m_cap * 2 : 4);
        m_arr[m_size++] = c->clone();
    }

    void Team::removeMember(const std::string& name) {
        for (std::size_t i = 0; i < m_size; ++i) {
            if (m_arr[i]->getName() == name) {
                delete m_arr[i];
                m_arr[i] = m_arr[m_size - 1];
                --m_size;
                return;
            }
        }
    }

    
    Character* Team::operator[](std::size_t idx) const {
        return (idx < m_size) ? m_arr[idx] : nullptr;
    }

    
    void Team::showMembers() const {
        if (m_size == 0 && m_name.empty()) {
            std::cout << "No team." << std::endl;
            return;
        }
        std::cout << "[Team] " << m_name << std::endl;
        for (std::size_t i = 0; i < m_size; ++i) {
            std::cout<< "    " << (i + 1) << ": " << *m_arr[i] << std::endl;
        }
    }

} 
//Samuel Tedros
//118869247
//stedros@myseneca.ca
//October 12th, 2025