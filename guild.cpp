#include "guild.h"

namespace seneca {

    void Guild::freeArr() {
        delete[] m_arr;
        m_arr = nullptr;
        m_size = m_cap = 0;
    }

    void Guild::reserve(std::size_t nc) {
        if (nc <= m_cap) return;
        Character** tmp = new Character * [nc] {};
        for (std::size_t i = 0; i < m_size; ++i) tmp[i] = m_arr[i];
        delete[] m_arr;
        m_arr = tmp;
        m_cap = nc;
    }

    Guild::Guild(const char* name) : m_name(name ? name : "") {}

    Guild::Guild(const Guild& other) : m_name(other.m_name) {
        reserve(other.m_size);
        for (std::size_t i = 0; i < other.m_size; ++i) m_arr[i] = other.m_arr[i];
        m_size = other.m_size;
    }

    Guild& Guild::operator=(const Guild& other) {
        if (this != &other) {
            freeArr();
            m_name = other.m_name;
            reserve(other.m_size);
            for (std::size_t i = 0; i < other.m_size; ++i) m_arr[i] = other.m_arr[i];
            m_size = other.m_size;
        }
        return *this;
    }

    Guild::Guild(Guild&& other) noexcept
        : m_arr(other.m_arr), m_size(other.m_size), m_cap(other.m_cap), m_name(std::move(other.m_name)) {
        other.m_arr = nullptr; other.m_size = other.m_cap = 0;
    }

    Guild& Guild::operator=(Guild&& other) noexcept {
        if (this != &other) {
            freeArr();
            m_arr = other.m_arr; m_size = other.m_size; m_cap = other.m_cap;
            m_name = std::move(other.m_name);
            other.m_arr = nullptr; other.m_size = other.m_cap = 0;
        }
        return *this;
    }

    Guild::~Guild() { freeArr(); }

    void Guild::addMember(Character* c) {
        if (!c) return;
        const std::string& nm = c->getName();
        for (std::size_t i = 0; i < m_size; ++i) {
            if (m_arr[i]->getName() == nm) return;
        }
        if (m_size == m_cap) reserve(m_cap ? m_cap * 2 : 4);
        m_arr[m_size++] = c;
        c->setHealthMax(c->getHealthMax() + 300);
    }

    void Guild::removeMember(const std::string& name) {
        for (std::size_t i = 0; i < m_size; ++i) {
            if (m_arr[i]->getName() == name) {

                // apply your health adjustment
                m_arr[i]->setHealthMax(m_arr[i]->getHealthMax() - 300);

                // shift everything after i one slot to the left
                for (std::size_t j = i + 1; j < m_size; ++j) {
                    m_arr[j - 1] = m_arr[j];
                }

                // optional: clear the tail slot
                m_arr[m_size - 1] = nullptr;
                --m_size;
                return;
            }
        }
    }

    //void Guild::removeMember(const std::string& name) {
    //    for (std::size_t i = 0; i < m_size; ++i) {
    //        if (m_arr[i]->getName() == name) {
    //            m_arr[i]->setHealthMax(m_arr[i]->getHealthMax() - 300);
    //            m_arr[i] = m_arr[m_size - 1];
    //            --m_size;
    //            return;
    //        }
    //    }
    //}

    Character* Guild::operator[](std::size_t idx) const {
        return (idx < m_size) ? m_arr[idx] : nullptr;
    }

    void Guild::showMembers() const {
        if (m_size == 0 && m_name.empty()) {
            std::cout << "No guild." << std::endl;
            return;
        }
        std::cout << "[Guild] " << m_name << std::endl;
        for (std::size_t i = 0; i < m_size; ++i) {
            std::cout << "    " << (i + 1) << ": " << *m_arr[i] << std::endl;
        }
    }

} 
//Samuel Tedros
//118869247
//stedros@myseneca.ca
//October 12th, 2025