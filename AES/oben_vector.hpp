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

/** \file oben_vector.hpp
 * \ingroup OBEN
 * \brief OBEN Vector
 */

//---------------------------------------------------------------------------
#ifndef OBEN_VECTOR_HPP
#define OBEN_VECTOR_HPP
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// Includes
//---------------------------------------------------------------------------
#include <algorithm>

#include "dstdint.h"
#include "errt.h"

namespace OBEN 
{

/**
 * \addtogroup OBEN
 * \{
 */

    /**
     * \brief This class implements a generic static storage array functionality
     */
    template <typename T, u16 maxSize>
    class vector
    {
    private:
        /**
        * \brief The array used to store elements of generic type T with number equal to maxSize.
        */
        T m_internalArray[maxSize];
        
        /**
        * \brief number of occupied elements inside the array (indices starting from this value contain invalid data)
        */
        u16 m_numElements;

        /**
        * \brief Stores the provided elements.
        *
        * \param[in] other
        */
        void CopyElementsFrom(const vector &other)
        {
            this->clear();
            for (u16 i = 0U; i < other.size(); ++i)
            {
                m_internalArray[i] = other.m_internalArray[i];
            }
            m_numElements = other.size();
        }

    public:

        typedef T* iterator;
        typedef const T* const_iterator;

        /**
        * \brief maximum number of elements that the generic storage can hold up to.
        */
        static const u16 m_maxSize = maxSize;
        
        /**
        * \brief resets the number of element to zero making the container empty and ready to be used again.
        */
        void clear() 
        { 
            m_numElements = 0U; 
        }

        vector() 
        {
            this->clear();
        }

        /**
        * \brief Vector Constructor.
        *
        * \param[in] other
        */
        vector(const vector &other)
        {
            CopyElementsFrom(other);
        }

        #if __cplusplus >= 201103L      
        vector(const std::initializer_list<T> &element_list) 
        {
            this->clear();
            m_numElements = element_list.size();
            u16 i = 0U;
            for (const T &el: element_list)
            {
                m_internalArray[i] = el;
                ++i;
            }
        }      
        #endif

        vector &operator=(const vector &other)
        {
            CopyElementsFrom(other);
            return *this;
        }

        /**
        * \brief return the current number of elements used by the container.
        *
        * \return: the number of occupied elements inside the generic storage.
        *
        */
        u16 size() const 
        {
            return m_numElements;
        }

        
        /**
        * \brief tells whether the container has no elements or not.
        *
        * \return TRUE if container contains no elements and FALSE otherwise.
        */
        bool_T empty() const 
        {
            return m_numElements == 0U;
        }
        
        /**
        * \brief returns the maximum capacity of the container.
        */
        static u16 capacity()
        { 
            return m_maxSize; 
        }

        /**
        * \brief returns True if the container is full
        */
        bool_T full() const 
        { 
            return m_numElements == m_maxSize; 
        }

        /**
        * \brief delete one element at (index) by replacing it with the last element in the container , then decrease the number of element value by one .
        *        Asserts false if the index is out of bounds.
        * 
        * \param[in]: index, the index of the element that needs to be erased from the storage.
        */
        void erase(const u16 index) 
        {
            if (index < m_numElements)
            {
                if (index != (m_numElements - 1U))
                {
                    // not last item in the array.
                    // swap to be deleted item with last one.
                    m_internalArray[index] = m_internalArray[m_numElements - 1U];
                }
                else
                {
                    // do nothing.
                }
                m_numElements--;
            }
            else
            {
                XOBEN_ERRT(FALSE, ERRT_ASSERT);
            }
        }

        /**
        * \brief Get first element.
        *
        * \return element
        */
        iterator begin()
        {
            return &m_internalArray[0];
        }

        /**
        * \brief Get last element.
        *
        * \return element
        */
        iterator end()
        {
            return &m_internalArray[m_numElements];
        }

        /**
        * \brief Get first element.
        *
        * \return element
        */
        const_iterator begin() const
        {
            return &m_internalArray[0];
        }

        /**
        * \brief Get last element.
        *
        * \return element
        */
        const_iterator end() const
        {
            return &m_internalArray[m_numElements];
        }

        /**
        * \brief Add a new element at the end of the container
        *
        * \param[in] newElement
        *
        * \return result
        */
        bool_T push_back(const T &newElement) 
        {
            bool_T result = TRUE;
            if (m_numElements < m_maxSize)
            {
                m_internalArray[m_numElements] = newElement;
                m_numElements++;
            }
            else
            {
                result = FALSE;
            }
            return result;
        }

        /**
        * \brief returns a reference to the element with passed index.
        *
        * \param[in]: the index where the element needed is located.
        *
        * \return a reference to the element at index == index
        */
        T &operator[] (const u16 index)
        {
            XOBEN_ERRT(index < m_numElements, ERRT_ASSERT);
            return m_internalArray[index];
        }

        /**
        * \brief returns a constant reference to the element with passed index.
        *
        * \param[in]: the index where the element needed is located.
        *
        * \return a reference to the element at index == index
        */
        const T &operator[] (const u16 index) const
        {
            XOBEN_ERRT(index < m_numElements, ERRT_ASSERT);
            return m_internalArray[index];
        }

        /**
        * \brief sorts the internal array using a custom compare function.
        *
        * \param[in]: compare, the custom compare function that compares two elments in the array.
        */
        template<class CompareFunc>
        void sort(CompareFunc compare) const
        {
            std::sort(m_internalArray, m_internalArray + m_numElements, compare);
        }
    };

/**
 * \}
 */

} //namespace OBEN 


#endif // OBEN_VECTOR_HPP
