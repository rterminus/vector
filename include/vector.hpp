#ifndef _VECTOR_HPP_
#define _VECTOR_HPP_

#include <algorithm>  // std::copy, std::equal, std::fill
#include <cassert>    // assert()
#include <cstddef>    // std::size_t
#include <iostream>   // std::cout, std::endl
#include <iterator>   // std::advance, std::begin(), std::end(), std::ostream_iterator
#include <stdexcept>
#include <initializer_list>  // std::initializer_list

/// Sequence container namespace.
namespace sc {
/// This class implements the ADT list with dynamic array.
/*!
 * @brief sc::vector is a sequence container that encapsulates dynamic size arrays.
 *
 * The elements are stored contiguously, which means that elements can
 * be accessed not only through iterators, but also using offsets to
 * regular pointers to elements.
 * This means that a pointer to an element of a vector may be passed to
 * any function that expects a pointer to an element of an array.
 *
 * @tparam T The type of the elements.
 */
template <typename T>
class vector {
  //=== Aliases
public:
  using size_type = unsigned long;         //!< The size type.
  using difference_type = std::ptrdiff_t;  //!< The signed type for iterators
  using value_type = T;                    //!< The value type.
  using pointer = value_type*;             //!< Pointer to a value in the container.
  using const_pointer = const T*;          //!< Const ptr to a value in the container.
  using reference = value_type&;           //!< Reference to a value in the container.
  using const_reference = const T&;        //!< Const ref to a value in the container.

  /*!
   * @brief sc::vector::iterator is an iterator designed for the sc::vector class.
   * @tparam U The type of the vector elements.
   */
  template <typename U>
  class RandomAccessIterator {
  public:
    using iterator_category = std::random_access_iterator_tag;
    using difference_type = std::ptrdiff_t;
    using value_type = U;
    using pointer = value_type*;
    using reference = value_type&;

  private:
    pointer m_ptr;
    template <typename> friend class RandomAccessIterator;

  public:
    //== CONSTRUCTORS
    /*!
     * @brief Class constructor that initializes with a specific pointer.
     *
     * @param ptr Pointer to be initialized. Defaults to nullptr.
     */
    RandomAccessIterator(pointer ptr = nullptr) { m_ptr = ptr; }
    /*!
     * @brief Copy constructor.
     *
     * @param other Iterator to be copied.
     */
    RandomAccessIterator(const RandomAccessIterator& other) = default;
    /*!
     * @brief Conversion constructor. Allows iterator to const_iterator conversion.
     *
     * @param other Iterator of potentially different constness to be copied.
     */
    template <typename OtherU>
    RandomAccessIterator(const RandomAccessIterator<OtherU>& other) { m_ptr = other.m_ptr; }
    /*!
     * @brief '=' operator overloading. Copies iterator from another itr.
     *
     * @param other Iterator to copy `this` from.
     * @return Reference to the new iterator.
     */
    RandomAccessIterator& operator=(const RandomAccessIterator& other) {
      if (this == &other) {
        return *this;
      }

      this->m_ptr = other.m_ptr;

      return *this;
    }

    //== OPERATORS
    /*!
     * @brief '*' operator overloading. De-references iterator.
     *
     * @return De-referenced value of ptr.
     */
    reference operator*() const { return *m_ptr; }
    /*!
     * @brief '++' pre-fixed operator overloading. Increments iterator.
     *
     * @return Reference to the incremented iterator.
     */
    RandomAccessIterator& operator++() {
      m_ptr++;
      return *this;
    }
    /*!
     * @brief '++' post-fixed operator overloading.
     * Increments iterator after returning pre-increment.
     *
     * @return Reference to the pre-incremented iterator.
     */
    RandomAccessIterator operator++(int) {
      RandomAccessIterator backup{ *this };
      m_ptr++;
      return backup;
    }
    /*!
     * @brief '--' pre-fixed operator overloading. Decrements iterator.
     *
     * @return Reference to the decremented iterator.
     */
    RandomAccessIterator& operator--() {
      m_ptr--;
      return *this;
    }
    /*!
     * @brief '--' post-fixed operator overloading.
     * Decrements iterator after returning pre-decrement.
     *
     * @return Reference to the pre-decremented iterator.
     */
    RandomAccessIterator operator--(int) {
      RandomAccessIterator backup{ *this };
      m_ptr--;
      return backup;
    }
    /*!
     * @brief '+' operator overloading.
     * Increments the iterator 'jump' times.
     *
     * @param jump Size of jump to be added.
     * @param itr Iterator to be added upon.
     * @return Iterator after addition of jump.
     */
    friend RandomAccessIterator operator+(difference_type jump, const RandomAccessIterator& itr) {
      return RandomAccessIterator(itr.m_ptr + jump);
    }
    /*!
     * @brief '+' operator overloading.
     * Increments the iterator 'jump' times.
     *
     * @param itr Iterator to be added upon.
     * @param jump Size of jump to be added.
     * @return Iterator after addition of jump.
     */
    friend RandomAccessIterator operator+(const RandomAccessIterator& itr, difference_type jump) {
      return RandomAccessIterator(itr.m_ptr + jump);
    }
    /*!
     * @brief '-' operator overloading.
     * Decrements the iterator 'jump' times.
     *
     * @param jump Size of jump to be subtracted.
     * @param itr Iterator to be subtracted upon.
     * @return Iterator after subtraction of jump.
     */
    friend RandomAccessIterator operator-(const RandomAccessIterator& itr, difference_type jump) {
      return RandomAccessIterator(itr.m_ptr - jump);
    }
    /*!
     * @brief '+=' operator overloading.
     * Increments the iterator 'jump' times.
     *
     * @param jump Size of jump to be added.
     * @return Reference to iterator after addition of jump.
     */
    RandomAccessIterator& operator+=(difference_type jump) {
      m_ptr += jump;
      return *this;
    }
    /*!
     * @brief '+=' operator overloading.
     * Decrements the iterator 'jump' times.
     *
     * @param jump Size of jump to be subtracted.
     * @return Reference to iterator after subtraction of jump.
     */
    RandomAccessIterator& operator-=(difference_type jump) {
      m_ptr -= jump;
      return *this;
    }
    /*!
     * @brief '-' operator overloading.
     * Calculates difference between two iterators.
     *
     * @param rhs Iterator to calculate difference upon.
     * @return difference_type distance between iterators.
     */
    template <typename OtherU>
    difference_type operator-(const RandomAccessIterator<OtherU>& rhs) const {
      return this->m_ptr - rhs.m_ptr;
    }
    /*!
     * @brief '<' operator overloading. Checks if this iterator is before another.
     *
     * @tparam OtherU Type of the other iterator.
     * @param other Iterator to compare with.
     * @return True if this iterator points to a memory address before 'other'.
     */
    template <typename OtherU>
    bool operator<(const RandomAccessIterator<OtherU>& other) const { return this->m_ptr < other.m_ptr; }
    /*!
     * @brief '<=' operator overloading.
     *
     * @tparam OtherU Type of the other iterator.
     * @param other Iterator to compare with.
     * @return True if this iterator's address is less than or equal to 'other'.
     */
    template <typename OtherU>
    bool operator<=(const RandomAccessIterator<OtherU>& other) const { return this->m_ptr <= other.m_ptr; }
    /*!
     * @brief '>' operator overloading. Checks if this iterator is after another.
     *
     * @tparam OtherU Type of the other iterator.
     * @param other Iterator to compare with.
     * @return True if this iterator points to a memory address after 'other'.
     */
    template <typename OtherU>
    bool operator>(const RandomAccessIterator<OtherU>& other) const { return this->m_ptr > other.m_ptr; }
    /*!
     * @brief '>=' operator overloading.
     *
     * @tparam OtherU Type of the other iterator.
     * @param other Iterator to compare with.
     * @return True if this iterator's address is greater than or equal to 'other'.
     */
    template <typename OtherU>
    bool operator>=(const RandomAccessIterator<OtherU>& other) const { return this->m_ptr >= other.m_ptr; }
    /*!
     * @brief '==' operator overloading. Checks if two iterators are at the same position.
     *
     * @tparam OtherU Type of the other iterator.
     * @param other Iterator to compare with.
     * @return True if both iterators point to the same memory address.
     */
    template <typename OtherU>
    bool operator==(const RandomAccessIterator<OtherU>& other) const { return this->m_ptr == other.m_ptr; }
    /*!
     * @brief '!=' operator overloading. Checks if two iterators are at different positions.
     *
     * @tparam OtherU Type of the other iterator.
     * @param other Iterator to compare with.
     * @return True if iterators point to different memory addresses.
     */
    template <typename OtherU>
    bool operator!=(const RandomAccessIterator<OtherU>& other) const { return this->m_ptr != other.m_ptr; }
  };
  using iterator = RandomAccessIterator<value_type>;
  using const_iterator = RandomAccessIterator<const value_type>;

  //=== [I] SPECIAL MEMBERS (6 OF THEM)
  /*!
   * @brief Class constructor that initializes with a specific capacity.
   *
   * @param capacity Initial capacity. Defaults to 0.
   */
  explicit vector(size_type capacity = 0) {
    m_capacity = capacity;
    m_end = capacity;

    if (capacity == 0)
      m_storage = nullptr;
    else {
      m_storage = new value_type[m_capacity];
      std::fill(m_storage, m_storage + m_capacity, value_type{});
    }
  }
  /*!
   * @brief Copy constructor. Creates new instance with deep copy.
   *
   * @param other Vector instance to be copied.
   */
  vector(const vector& other) : m_end{ other.m_end }, m_capacity{ other.m_capacity } {
    m_storage = new value_type[other.m_capacity];
    std::copy(other.m_storage, other.m_storage + other.m_end, m_storage);
  }
  /*!
   * @brief Class destructor.
   */
  virtual ~vector() { delete[] m_storage; }
  /*!
   * @brief Constructor by initializer list.
   *
   * @param il Element list to be copied.
   */
  vector(const std::initializer_list<T>& il) {
    m_capacity = il.size();
    m_end = m_capacity;
    m_storage = new value_type[m_capacity];

    std::copy(il.begin(), il.end(), m_storage);
  }
  /*!
   * @brief Constructor by range.
   *
   * @tparam InputItr Read-only iterator of the range.
   * @param first Iterator to the first element to be copied. (inclusive)
   * @param last Iterator to the end of the range to be copied. (exclusive)
   */
  template <typename InputItr>
  vector(InputItr first, InputItr last) {
    m_capacity = (size_t)std::distance(first, last);
    m_end = m_capacity;
    m_storage = new value_type[m_capacity];

    std::copy(first, last, m_storage);
  }

  //=== [I.i] OPERATORS
  /*!
   * @brief '=' operator overloading. Assigns values from another vector.
   *
   * @param other Vector to copy from.
   * @return Reference to the updated vector.
   */
  vector& operator=(const vector& other) {
    if (this == &other) {
      return *this;
    }

    // Guarantees sufficient capacity before copying elements to avoid buffer overflow.
    reserve(other.m_end);
    m_end = other.m_end;

    std::copy(other.m_storage, other.m_storage + other.m_end, m_storage);

    return *this;
  }

  /*!
   * @brief '=' operator overloading. Assigns values from an initializer list.
   *
   * @param il Initializer list to copy from.
   * @return Reference to the updated vector.
   */
  vector& operator=(const std::initializer_list<value_type>& il) {
    reserve(il.size());
    m_end = il.size();

    std::copy(il.begin(), il.end(), m_storage);

    return *this;
  }

  //=== [II] ITERATORS
  /*!
   * @brief Returns iterator to the beginning.
   *
   * @return Iterator pointing to the first element.
   */
  iterator begin() { return iterator(m_storage); }
  /*!
   * @brief Returns iterator to the end.
   *
   * @return Iterator pointing to the element following the last element.
   */
  iterator end() { return iterator(m_storage + m_end); }
  /*!
   * @brief Returns constant iterator to the beginning.
   *
   * @return Constant iterator pointing to the first element.
   */
  const_iterator cbegin() const { return const_iterator(m_storage); }
  /*!
   * @brief Returns constant iterator to the end.
   *
   * @return Constant iterator pointing to the element following the last element.
   */
  const_iterator cend() const { return const_iterator(m_storage + m_end); }

  // [III] Capacity
  /*!
   * @brief Returns the number of elements.
   *
   * @return The current size of the vector.
   */
  [[nodiscard]] size_type size() const { return m_end; }
  /*!
   * @brief Returns the total storage capacity.
   *
   * @return The maximum number of elements before reallocation is needed.
   */
  [[nodiscard]] size_type capacity() const { return m_capacity; }
  /*!
   * @brief Checks if vector is empty.
   *
   * @return True if the vector contains zero elements.
   */
  [[nodiscard]] bool empty() const { return m_end == 0; }

  // [IV] Modifiers
  /*!
   * @brief Clears the contents of the vector. Size becomes 0.
   */
  void clear() { m_end = 0; }
  /*!
   * @brief Adds an element to the end of the vector.
   *
   * @param value Value to be appended.
   */
  void push_back(const_reference value) {
    check_and_reserve();

    m_storage[m_end++] = value;
  }
  /*!
   * @brief Removes the last element of the vector.
   */
  void pop_back() {
    if (empty()) {
      throw std::length_error("[pop_back]: vector is empty!");
    }

    m_end--;
  }

  //== INSERT VARIATIONS
  /*!
   * @brief Inserts value at specified position.
   *
   * @param pos Iterator to the position to insert.
   * @param value Value to be inserted.
   * @return Iterator pointing to the inserted value.
   */
  iterator insert(iterator pos, const_reference value) {
    auto distance = pos - begin();

    check_and_reserve();

    auto new_pos = begin() + distance;

    auto itr = end();
    // Shifts elements to the right to open up space.
    while (itr != new_pos) {
      *itr = *(itr - 1);
      --itr;
    }

    *new_pos = value;
    m_end++;

    return new_pos;
  }
  /*!
   * @brief Inserts value at specified constant position.
   *
   * @param pos Constant iterator to the position to insert.
   * @param value Value to be inserted.
   * @return Iterator pointing to the inserted value.
   */
  iterator insert(const_iterator pos, const_reference value) {
    auto distance = pos - begin();

    check_and_reserve();

    auto new_pos = begin() + distance;

    auto itr = end();
    while (itr != new_pos) {
      *itr = *(itr - 1);
      --itr;
    }

    *new_pos = value;
    m_end++;

    return new_pos;
  }
  /*!
   * @brief Inserts range of elements at specified position.
   *
   * @tparam InputItr Iterator type for the range.
   * @param pos Iterator to the position to insert.
   * @param first Iterator to the first element to be inserted.
   * @param last Iterator to the end of the range to be inserted.
   * @return Iterator pointing to the first inserted value.
   */
  template <typename InputItr>
  iterator insert(iterator pos, InputItr first, InputItr last) {
    auto size = std::distance(first, last);
    auto distance = pos - begin();

    reserve(m_capacity + size);

    auto new_pos = begin() + distance;

    auto itr = end();
    while (itr != new_pos) {
      --itr;
      *(itr + size) = *itr;
    }

    auto curr = new_pos;
    for (auto itr{ first }; itr != last; ++itr) {
      *curr = *itr;
      ++curr;
    }
    m_end += size;

    return new_pos;
  }
  /*!
   * @brief Inserts range of elements at specified constant position.
   *
   * @tparam InputItr Iterator type for the range.
   * @param pos Constant iterator to the position to insert.
   * @param first Iterator to the first element to be inserted.
   * @param last Iterator to the end of the range to be inserted.
   * @return Iterator pointing to the first inserted value.
   */
  template <typename InputItr>
  iterator insert(const_iterator pos, InputItr first, InputItr last) {
    auto size = std::distance(first, last);
    auto distance = pos - begin();

    reserve(m_capacity + size);

    auto new_pos = begin() + distance;

    auto itr = end();
    while (itr != new_pos) {
      --itr;
      *(itr + size) = *itr;
    }

    auto curr = new_pos;
    for (auto itr{ first }; itr != last; ++itr) {
      *curr = *itr;
      ++curr;
    }
    m_end += size;

    return new_pos;
  }
  /*!
   * @brief Inserts initializer list at specified position.
   *
   * @param pos Iterator to the position to insert.
   * @param ilist Initializer list to be inserted.
   * @return Iterator pointing to the first inserted value.
   */
  iterator insert(iterator pos, const std::initializer_list<value_type>& ilist) {
    return insert(pos, ilist.begin(), ilist.end());
  }
  /*!
   * @brief Inserts initializer list at specified constant position.
   *
   * @param pos Constant iterator to the position to insert.
   * @param ilist Initializer list to be inserted.
   * @return Iterator pointing to the first inserted value.
   */
  iterator insert(const_iterator pos, const std::initializer_list<value_type>& ilist) {
    return insert(pos, ilist.begin(), ilist.end());
  }

  //== RESERVERS and RESIZERS
  /*!
   * @brief Requests that the vector capacity be at least enough to contain new_capacity elements.
   *
   * @param new_capacity Minimum capacity for the vector.
   */
  void reserve(size_type new_capacity) {
    if (new_capacity <= m_capacity) {
      return;
    }

    pointer new_storage = new value_type[new_capacity];

    for (size_type idx{ 0 }; idx < m_end; ++idx) {
      new_storage[idx] = m_storage[idx];
    }
    delete[] m_storage;

    m_storage = new_storage;
    m_capacity = new_capacity;
  }
  /*!
   * @brief Checks if vector is full and doubles capacity if needed.
   */
  void check_and_reserve() {
    if (m_end == m_capacity) {
      size_type new_capacity = (m_capacity == 0) ? 1 : m_capacity * 2;
      reserve(new_capacity);
    }
  }
  /*!
   * @brief Requests the container to reduce its capacity to fit its size.
   */
  void shrink_to_fit() {
    if (m_end == m_capacity) {
      return;
    }

    pointer new_storage = new value_type[m_end];

    std::copy(m_storage, m_storage + m_end, new_storage);
    delete[] m_storage;

    m_storage = new_storage;
    m_capacity = m_end;
  }

  // ASSIGN VARIATIONS
  /*!
   * @brief Replaces the contents with 'count' copies of 'value'.
   *
   * @param count Number of elements to be assigned.
   * @param value Value to fill the vector with.
   */
  void assign(size_type count, const_reference value) {
    clear();

    reserve(count);
    m_end = count;

    std::fill(m_storage, m_storage + m_end, value);
  }
  /*!
   * @brief Replaces the contents with copies of those in the initializer list.
   *
   * @param ilist Initializer list to assign from.
   */
  void assign(const std::initializer_list<T>& ilist) {
    clear();

    auto size = ilist.size();
    reserve(size);
    m_end = size;

    std::copy(ilist.begin(), ilist.end(), m_storage);
  }
  /*!
   * @brief Replaces the contents with copies of those in the range.
   *
   * @tparam InputItr Iterator type for the range.
   * @param first Iterator to the first element of the range.
   * @param last Iterator to the end of the range.
   */
  template <typename InputItr>
  void assign(InputItr first, InputItr last) {
    clear();

    auto distance = std::distance(first, last);
    reserve(distance);
    m_end = distance;

    std::copy(first, last, m_storage);
  }

  // ERASE VARIATIONS
  /*!
   * @brief Removes element at specific position.
   *
   * @param pos Iterator to the element to remove.
   * @return Iterator following the last removed element.
   */
  iterator erase(iterator pos) {
    auto itr = pos;
    while (itr != end() - 1) {
      *itr = *(itr + 1);
      itr++;
    }
    m_end--;

    return pos;
  }
  /*!
   * @brief Removes element at specific constant position.
   *
   * @param pos Constant iterator to the element to remove.
   * @return Iterator following the last removed element.
   */
  iterator erase(const_iterator pos) {
    // Calculates distance to convert const_iterator safely into a modifiable iterator.
    return erase(begin() + (pos - cbegin()));
  }
  /*!
   * @brief Removes elements in the given range.
   *
   * @param first Iterator to the first element to remove.
   * @param last Iterator to the end of the range to remove.
   * @return Iterator following the last removed element.
   */
  iterator erase(iterator first, iterator last) {
    auto size = std::distance(first, last);
    auto pos = first;

    while (last != end()) {
      *first = *last;
      first++;
      last++;
    }
    m_end -= size;

    return pos;
  }
  /*!
   * @brief Removes elements in the given constant range.
   *
   * @param first Constant iterator to the first element to remove.
   * @param last Constant iterator to the end of the range to remove.
   * @return Iterator following the last removed element.
   */
  iterator erase(const_iterator first, const_iterator last) {
    // Calculates distance to convert const_iterator safely into a modifiable iterator.
    return erase(begin() + (first - cbegin()), begin() + (last - cbegin()));
  }

  // [V] Element access
  /*!
   * @brief Access the last element.
   *
   * @return Const reference to the last element.
   */
  const_reference back() const { return m_storage[m_end - 1]; }
  /*!
   * @brief Access the first element.
   *
   * @return Const reference to the first element.
   */
  const_reference front() const { return *m_storage; }
  /*!
   * @brief Access the last element.
   *
   * @return Reference to the last element.
   */
  reference back() { return m_storage[m_end - 1]; }
  /*!
   * @brief Access the first element.
   *
   * @return Reference to the first element.
   */
  reference front() { return *m_storage; }
  /*!
   * @brief '[]' operator overloading. Accesses element at index without bounds checking.
   *
   * @param idx Index of the element.
   * @return Const reference to the element.
   */
  const_reference operator[](size_type idx) const { return m_storage[idx]; }
  /*!
   * @brief '[]' operator overloading. Accesses element at index without bounds checking.
   *
   * @param idx Index of the element.
   * @return Reference to the element.
   */
  reference operator[](size_type idx) { return m_storage[idx]; }
  /*!
   * @brief Accesses element at index with bounds checking.
   *
   * @param idx Index of the element.
   * @return Const reference to the element.
   */
  const_reference at(size_type idx) const {
    if (idx >= m_end) {
      throw std::out_of_range("[at]: position is out of range!");
    }

    return m_storage[idx];
  }
  /*!
   * @brief Accesses element at index with bounds checking.
   *
   * @param idx Index of the element.
   * @return Reference to the element.
   */
  reference at(size_type idx) {
    if (idx >= m_end) {
      throw std::out_of_range("[at]: position is out of range!");
    }

    return m_storage[idx];
  }
  /*!
   * @brief Direct access to the underlying array.
   *
   * @return Pointer to the underlying array.
   */
  pointer data() { return m_storage; }
  /*!
   * @brief Direct access to the underlying array.
   *
   * @return Constant pointer to the underlying array.
   */
  const_pointer data() const { return m_storage; }

  // [VII] Friend functions.
  /*!
   * @brief '<<' operator overloading. Prints the vector.
   *
   * @param os Output stream.
   * @param vec Vector to be printed.
   * @return Reference to the output stream.
   */
  friend std::ostream& operator<<(std::ostream& os, const vector<T>& vec) {
    // O que eu quero imprimir???
    os << "{ ";
    for (auto i{ 0U }; i < vec.m_capacity; ++i) {
      if (i == vec.m_end) {
        os << "| ";
      }
      os << vec.m_storage[i] << " ";
    }
    os << "}, m_end=" << vec.m_end << ", m_capacity=" << vec.m_capacity;
    return os;
  }

  /*!
   * @brief Swaps the contents of two vectors.
   *
   * @param first First vector.
   * @param second Second vector.
   */
  friend void swap(vector<T>& first, vector<T>& second) noexcept {
    // enable ADL
    using std::swap;

    // Swap each member of the class.
    swap(first.m_end, second.m_end);
    swap(first.m_capacity, second.m_capacity);
    swap(first.m_storage, second.m_storage);
  }

private:
  /*!
   * @brief Checks if vector has reached its maximum capacity.
   *
   * @return True if size is equal to capacity.
   */
  [[nodiscard]] bool full() const { return m_end == m_capacity; }

  size_type m_end;       //!< The list's current size.
  size_type m_capacity;  //!< The list's storage capacity.
  T* m_storage;          //!< The list's data storage area.
};

// [VI] Operators
/*!
 * @brief '==' operator overloading. Compares two vectors for equality.
 *
 * @tparam T Type of elements.
 * @param lhs Left-hand side vector.
 * @param rhs Right-hand side vector.
 * @return True if vectors are equal in size and elements.
 */
template <typename T>
bool operator==(const vector<T>& lhs, const vector<T>& rhs) {
  if (lhs.size() != rhs.size()) {
    return false;
  }

  return std::equal(lhs.cbegin(), lhs.cend(), rhs.cbegin(), rhs.cend());
}
/*!
 * @brief '!=' operator overloading. Compares two vectors for inequality.
 *
 * @tparam T Type of elements.
 * @param lhs Left-hand side vector.
 * @param rhs Right-hand side vector.
 * @return True if vectors are not equal.
 */
template <typename T>
bool operator!=(const vector<T>& lhs, const vector<T>& rhs) {
  if (lhs.size() != rhs.size()) {
    return true;
  }

  return !(lhs == rhs);
}

}  // namespace sc.

#endif
