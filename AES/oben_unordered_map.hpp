/******************************************************************************/
/*                                                                            */
/*   Valeo Schalter und Sensoren GmbH                                         */
/*   Laiernstrasse 12                                                         */
/*   74321 Bietigheim-Bissingen                                               */
/*                                                                            */
/*   All rights reserved. Distribution or duplication without previous        */
/*   written agreement of the owner prohibited.                               */
/*                                                                            */
/******************************************************************************/

/** \file oben_unordered_map.hpp
 * \ingroup OBEN
 * \brief OBEN Unordered Map
 */


#ifndef OBEN_UNORDERED_MAP_HPP
#define OBEN_UNORDERED_MAP_HPP

#include "dstdint.h"
#include "errt.h"

#include <utility>
#if __cplusplus >= 201103L
#include <initializer_list>
#endif
#include "oben_vector.hpp"

namespace OBEN 
{

/**
 * \addtogroup OBEN
 * \{
 */

    /**
     * \brief This class implements a generic static storage array functionality
     */
    template <typename TKey, typename TVal, u16 maxSize>
    class unordered_map
    {
    public:
        typedef std::pair<TKey, TVal> entry_type;
        
    private:
        static const u16 INVALID_INDEX = maxSize;

        /**
        * \brief The vector used to store elements of generic type TVal with number equal to maxSize.
        */
        vector<entry_type, maxSize> m_internalVector;

        /**
         * \brief Get the index of provided key.
         *
         * \param[in] key
         * \return result
         *
         * \verification
         * \vrevw
         */
        u16 IndexOf(const TKey &key) const
        {
            u16 result = INVALID_INDEX;
            for (u16 i = 0U; i < size(); ++i)
            {
                if (m_internalVector[i].first == key)
                {
                    result = i;
                    break;
                }
            }
            return result;
        }

    public:

        typedef entry_type* iterator;
        typedef const entry_type* const_iterator;

        /**
        * \brief maximum number of elements that the generic storage can hold up to.
        */
        static const u16 m_maxSize = maxSize;
        
        /**
        * \brief resets the number of element to zero making the container empty and ready to be used again.
        */
        void clear() 
        { 
            m_internalVector.clear();
        }

        unordered_map() 
        {
            this->clear();
        }

        unordered_map(const unordered_map &other): m_internalVector(other.m_internalVector)
        {
        }

        unordered_map(const entry_type elemets[]): m_internalVector(elemets)
        {
        }

        unordered_map &operator=(const unordered_map &other)
        {
            m_internalVector = other.m_internalVector;
            return *this;
        }

        #if __cplusplus >= 201103L
        
        unordered_map(const std::initializer_list<std::pair<TKey, TVal>> &element_list)
            : m_internalVector(element_list)
        {
        }
        
        #endif

        /**
        * \brief return the current number of elements used by the container.
        *
        * \return: the number of occupied elements inside the generic storage.
        *
        */
        u16 size() const 
        {
            return m_internalVector.size();
        }

        
        /**
        * \brief tells whether the container has no elements or not.
        *
        * \return TRUE if container contains no elements and FALSE otherwise.
        */
        bool_T empty() const 
        {
            return m_internalVector.empty();
        }
        
        /**
        * \brief returns the maximum capacity of the container.
        * \return capacity
        */
        u16 capacity() 
        { 
            return m_internalVector.capacity();
        }

        /**
        * \brief returns True if the container is full
        * \return full
        */
        bool_T full() const 
        { 
            return m_internalVector.full();
        }

        /**
        * \brief internal vector begin
        * \return begin
        */
        iterator begin()
        {
            return m_internalVector.begin();
        }

        /**
        * \brief internal vector end
        * \return end
        */
        iterator end()
        {
            return m_internalVector.end();
        }

        /**
        * \brief internal vector begin
        * \return begin
        */
        const_iterator begin() const
        {
            return m_internalVector.begin();
        }

        /**
        * \brief internal vector end
        * \return end
        */
        const_iterator end() const
        {
            return m_internalVector.end();
        }

        /**
        * \brief checks if provided key is contained
        * \param[in] key
        * \return result
        */
        bool_T ContainsKey(const TKey &key) const
        {
            return IndexOf(key) != INVALID_INDEX;
        }

        /**
        * \brief Set value for the given key (doesn't check that the key exists)
        *
        * \param[in] key
        * \param[in] value
        * \return result
        */
        bool_T Insert(const TKey &key, const TVal &value) 
        {
            bool_T result = TRUE;
            if (size() < m_maxSize)
            {
                (void)m_internalVector.push_back(entry_type(key, value));
            }
            else
            {
                result = FALSE;
            }
            return result;
        }

        /**
        * \brief Set value for the given key (will add a new element if the key doesn't exist)
        *
        * \param[in] key
        * \param[in] value
        * \return result
        */
        bool_T InsertOrAssign(const TKey &key, const TVal &value) 
        {
            bool_T result = TRUE;
            const u16 existing_index = IndexOf(key);
            if (existing_index != INVALID_INDEX)
            {
                m_internalVector[existing_index].second = value;
            }
            else if (size() < m_maxSize)
            {
                (void)m_internalVector.push_back(entry_type(key, value));
            }
            else
            {
                result = FALSE;
            }
            return result;
        }

        /**
        * \brief Return internal vector.
        *
        * \return m_internalVector
        */
        const vector<entry_type, maxSize> &Items() const
        {
            return m_internalVector;
        }

        TVal &operator[] (const TKey &key)
        {
            const u16 existing_index = IndexOf(key);
            XOBEN_ERRT(existing_index != INVALID_INDEX, ERRT_ASSERT);
            return m_internalVector[existing_index].second;
        }

        /**
        * \brief Returns a constant reference to the element with passed index.
        *
        * \param[in] key
        *
        * \return reference
        */
        const TVal &operator[] (const TKey &key) const
        {
            const u16 existing_index = IndexOf(key);
            XOBEN_ERRT(existing_index != INVALID_INDEX, ERRT_ASSERT);
            return m_internalVector[existing_index].second;
        }

    };

/**
 * \}
 */

} //namespace OBEN 


#endif // OBEN_UNORDERED_MAP_HPP
