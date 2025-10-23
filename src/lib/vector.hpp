#ifndef _VECTOR_HPP_
#define _VECTOR_HPP_

#include <algorithm>        // std::copy, std::equal, std::fill
#include <cassert>          // assert()
#include <cstddef>          // std::size_t
#include <initializer_list> // std::initializer_list
#include <iostream>         // std::cout, std::endl
#include <iterator> // std::advance, std::begin(), std::end(), std::ostream_iterator
#include <limits> // std::numeric_limits<T>
#include <memory> // std::unique_ptr


template <typename T>
class random_iterator {
public:
  using value_type = T;
  using size_type = std::size_t;
  using difference_type = std::ptrdiff_t;
  using reference = value_type&;
  using const_reference = const value_type&;
  using pointer = value_type*;
  using const_pointer = const value_type*;
  using iterator_category = std::random_access_iterator_tag;
  using It = random_iterator;

  /// Regular Constructor
  random_iterator(pointer ptr = nullptr) : m_ptr{ ptr } { /* empty */ }

  /// Dereference operator, as in *it;
  reference operator*() { return *m_ptr; }

  /// Pre increment, as in ++it
  It& operator++() {
    ++m_ptr;
    return *this;
  }
  /// Pos increment, as in it++
  It operator++(int) {
    auto temp_it{ *this };  // Create a backup of the original iterator.
    ++(*this);              // Calling the pre increment operator.
    return temp_it;
  }
  /// Pre decrement, as in --it
  It& operator--() {
    --m_ptr;
    return *this;
  }
  /// Pos decrement, as in it--
  It operator--(int) {
    auto temp{ *this };  // Create a backup of the original iterator.
    --(*this);           // Calling pre decrement operator.
    return temp;
  }

  /// Jump forward increment, as in it += 10
  It& operator+=(difference_type n) {
    m_ptr += n;
    return *this;
  }
  /// Jump backward increment, as in it -= 4
  It& operator-=(difference_type n) {
    return (*this) += (-n);  // Call the +=() operator.
  }

  /// Offset iterator by n, as in  5 + it.
  friend It operator+(difference_type n, const It& rhs) {
    auto temp_it{ rhs };
    return temp_it += n;
  }
  /// Offset iterator by n, as in  it + 5.
  friend It operator+(const It& lhs, difference_type n) {
    auto temp_it{ lhs };
    return temp_it += n;
  }
  /// Offset iterator by n, as in  it - 5.
  friend It operator-(const It& lhs, difference_type n) {
    auto temp_it{ lhs };
    return temp_it += (-n);
  }

  /// Returns the offset (distance) between two iterators, as in it1 - it2
  difference_type operator-(const It& rhs) const { return m_ptr - rhs.m_ptr; }

  /// Dereference via index operator, as in x = it[3];
  reference operator[](size_type n) { return *(*this + n); }

  /// Relacional operators. always it < rhs, it > rhs, it <= rhs, it >= rhs.
  bool operator<(const It& rhs) const { return (rhs - *this) > 0; }
  bool operator>(const It& rhs) const { return rhs < *this; }
  bool operator<=(const It& rhs) const { return not(*this > rhs); }
  bool operator>=(const It& rhs) const { return not(*this < rhs); }

  /// difference as in it1 != it2
  bool operator!=(const It rhs) const { return (m_ptr != rhs.m_ptr); }
  bool operator==(const It rhs) const { return not(*this != rhs); }

private:
  pointer m_ptr;
};

/// Sequence container namespace.
namespace sc {
/// This class implements the ADT list with dynamic array.
/*!
 * sc::vector is a sequence container that encapsulates dynamic size arrays.
 *
 * The elements are stored contiguously, which means that elements can
 * be accessed not only through iterators, but also using offsets to
 * regular pointers to elements.
 * This means that a pointer to an element of a vector may be passed to
 * any function that expects a pointer to an element of an array.
 *
 * \tparam T The type of the elements.
 */
template <typename T> class vector {
  //=== Aliases
public:
  using value_type = T;
  using size_type = std::size_t;
  using reference = value_type&;
  using pointer = value_type*;
  using const_reference = const value_type&;
  using const_pointer = const value_type*;
  using diference_type = std::ptrdiff_t;
  using iterator = random_iterator<T>;
  using const_iterator = random_iterator<const T>;
  //!< The iterator, instantiated from a template class.
  

  //!< The const_iterator, instantiated from a template class.
  //class const_iterator {};

  //=== [I] SPECIAL MEMBERS (6 OF THEM)
  ///@brief standard vector constructor
  ///@param new_cap sets the capacity of the vector to the defined value (defaults to 0)
  
  explicit vector(size_type new_cap=0){
        //alocar o espaço 
        m_data = new value_type[new_cap];
        m_end = new_cap;
        m_capacity = new_cap;
        std::fill(m_data, m_data + m_end, value_type());
    }
  virtual ~vector() 
  {
    delete[] m_data;
  }
  /*
  vector<int> a = {1, 2, 3};
  vector<string> b = a;
  */
  ///@brief copies all elements and the capacity of the right hand side vector to the left hand side
  vector &operator=( vector &tocpy)
  {
    delete[] m_data;
    m_capacity=tocpy.m_capacity;
    m_end=tocpy.m_end;
    m_data = new value_type[tocpy.m_capacity];
    std::copy(tocpy.begin(), tocpy.end(), begin());
    return *this;
  }
  vector &operator=( const vector &tocpy)
  {
    delete[] m_data;
    m_capacity=tocpy.m_capacity;
    m_end=tocpy.m_end;
    m_data = new value_type[tocpy.m_capacity];
    std::copy(tocpy.cbegin(), tocpy.cend(), begin());
    return *this;
  }
  ///@brief copy constructor of the vector. 
  vector(vector &tocpy)
  {
    m_capacity=tocpy.m_capacity;
    m_end=tocpy.m_end;
    m_data = new value_type[tocpy.m_capacity];
    std::copy(tocpy.begin(), tocpy.end(), begin());
  }
  ///@brief copy constructor of the vector. 
  vector(const vector &tocpy)
  {
    m_capacity=tocpy.m_capacity;
    m_end=tocpy.m_end;
    m_data = new value_type[tocpy.m_capacity];
    std::copy(tocpy.begin(), tocpy.end(), begin());
  }
  ///@brief initiates a vector based on the initializer list provided
  ///@param il reference to the initializer list with the elements of the vector (typically in the format {T1, T2, T3, T4})
  vector(const std::initializer_list<T> &il)
  {
    m_data = new value_type[il.size()];
    m_capacity=il.size();
    m_end=m_capacity;
    std::copy(il.begin(), il.end(), m_data);
  }
  ///@brief range constructor of the vector
  template <typename InputItr> vector(InputItr beg, InputItr end){
    m_data = new value_type[end-beg];
    m_capacity = end - beg;
    m_end = m_capacity;
    std::copy(beg, end, m_data);
  }

  ///@return an iterator to the beginning of the vector
  iterator begin(){
        return iterator{&m_data[0]};
    }
  ///@return an iterator to the end of the vector
  iterator end(){
        return iterator{&m_data[m_end]};
    }
  ///@return a constant iterator to the beginning of the vector
  const_iterator cbegin() const{
        return const_iterator{ &m_data[0] };
    }
  ///@return an constant iterator to the end of the vector
  const_iterator cend() const{
        return const_iterator{&m_data[m_end]};
    }

  // [III] Capacity
  ///@return an unsigned int with the current size of the vector
  [[nodiscard]] size_type size() const {return m_end;}
  ///@return an unsigned int with the current capacity of the vector
  [[nodiscard]] size_type capacity() const {return m_capacity;}
  ///@return true if the vector size is 0 and false otherwise
  [[nodiscard]] bool empty() const {return m_end == 0;}

  // [IV] Modifiers
  ///@brief Erases all elements in the vector and sets the size to 0. Keeps the same capacity
  void clear(){
    pointer temp = new value_type[m_capacity];
    delete[] m_data;
    m_data = temp; 
    m_end=0;
  };
  ///@brief adds an element to the beginning of the vector
  ///@warning it has a linear time complexity
  void push_front(const_reference tofront)
  {
        if(m_end == m_capacity)
        {
          reserve(2*m_capacity);
        }
        iterator front = begin();
        iterator back = end();
        
        auto recover = *front;
        while(++front != back+1)
        {
          auto rec = *front;
          *front = recover; 
          recover = rec; 
        }
        m_end++;
        m_data[0] = tofront;    
  };
  ///@brief adds an element to the end of the vector
  void push_back(const value_type& object){
    if(m_end == m_capacity)
    {
      if(not m_capacity){
        reserve(2);
      }
      else{
        reserve(2*m_capacity);
      }
    }
    m_data[m_end++]=object;
  }
  ///@brief removes the last element of the vector
  void pop_back()
  {
    if(m_end != 0){
      m_end--;
    }
  }
  ///@brief removes the first element of the vector
  ///@warning has a linear time complexity
  void pop_front()
  {
    iterator runner, fin;
    runner = begin();
    fin = end();
    while (runner != fin-1)
    {
      *runner++ = *(runner+1);
    }
    m_end--;
  }
  ///@brief inserts an element to the defined position
  ///@param pos an iterator to the position you want to insert
  iterator insert(iterator pos, const_reference value){
    int idx = pos - begin();
    if(m_end == m_capacity)
    {
          reserve(2*m_capacity);
    }
    pos = begin() + idx;
    
        
      for(int i=m_end-1; i>=idx; --i)
      {
        *(begin() + i + 1) = *(begin() + i);
      }
      m_end++;
        
      *pos = value;
        
      return pos;
  }
  ///@brief inserts an element to the defined position
  ///@param pos a constant iterator to the position you want to insert
  iterator insert(const_iterator pos, const_reference value){
   int idx = pos - begin();
    if(m_end == m_capacity)
    {
          reserve(2*m_capacity);
    }
    pos = begin() + idx;
    
        
      for(int i=m_end-1; i>=idx; --i)
      {
        *(begin() + i + 1) = *(begin() + i);
      }
      m_end++;
        
      *pos = value;
        
      return pos;
  } // NAO TENHO CERTEZA DE QUANDO ESSA VERSÃO É CHAMADA E POR QUE NÃO ESTÁ DANDO ERRO POR IGUALAR UMA VARIAVEL AO CONST

  ///@brief inserts a range of elements to the defined position [first, last)
  ///@param pos an iterator to the position you want to insert
  ///@tparam InputItr the template for an iterator
  ///@param first beginning of the range you want to insert in the vector
  ///@param last the end of the range you want to insert in the vector 
  template <typename InputItr>
  iterator insert(iterator pos, InputItr first, InputItr last)
  {

    int idx = pos - begin();

    size_t tam = (last-first);
    
    while(m_end + tam > m_capacity)
    {
      reserve(2*m_capacity);
    }

    pos = begin() + idx;

    //  PUSH 
    for(int i=m_end-1; i>=idx; --i)
    {
      *(begin() + i + tam) = *(begin() + i);
    }

    for(int i=0; i<tam; ++i)
    {
      *(pos+i) = *(first+i); 
    }

    m_end += tam;

    return pos;
  }
  ///@brief inserts a range of elements to the defined position [first, last)
  ///@param pos a const iterator to the position you want to insert
  ///@tparam InputItr the template for an iterator
  ///@param first beginning of the range you want to insert in the vector
  ///@param last the end of the range you want to insert in the vector 
  template <typename InputItr>
  iterator insert(const_iterator pos, InputItr first, InputItr last){
    int idx = pos - begin();

    size_t tam = (last-first);
    
    while(m_end + tam > m_capacity)
    {
      reserve(2*m_capacity);
    }

    pos = begin() + idx;

    //  PUSH 
    for(int i=m_end-1; i>=idx; --i)
    {
      *(begin() + i + tam) = *(begin() + i);
    }

    for(int i=0; i<tam; ++i)
    {
      *(pos+i) = *(first+i); 
    }

    m_end += tam;

    return pos;
  }
  ///@brief inserts the elements of the to the defined position in the vector
  ///@param pos an iterator to the position you want to insert
  ///@param ilist the initializer_list to be inserted
  iterator insert(iterator pos, const std::initializer_list<value_type> &ilist)
  {
    return insert(pos, ilist.begin(), ilist.end());
  }
  ///@brief inserts the elements of the to the defined position in the vector
  ///@param pos a constant iterator to the position you want to insert
  ///@param ilist the initializer_list to be inserted
  iterator insert(const_iterator pos,
                const std::initializer_list<value_type> &ilist)
  {
     return insert(pos, ilist.begin(), ilist.end());
  }
  ///@brief reallocates the internal array of the vector to the specified capacity (will not reallocate if new_cap <= the old capacity)
  ///@param new_cap the new capacity
  ///@warning this function may invalidate iterators to the vector
  void reserve(size_type new_cap){
        if(new_cap <= m_capacity){
            return;
        }
        else{
            pointer temp = new value_type[new_cap];
            std::copy(this->begin(), this->end(), temp);
            delete[] m_data;
            m_data = temp; 
            std::fill(temp+m_capacity, temp+new_cap, value_type());
            m_capacity=new_cap;
        }
    }
  ///@brief shrinks the internal capacity of the vector to the current size of the vector
  ///@warning may invalidate iterators to the vector
  void shrink_to_fit()
  {
    pointer a = new value_type[m_end];
    std::copy(m_data, m_data+m_end, a);
    delete[] m_data;
    m_data = a;
    m_capacity = m_end;
  };

  ///@brief sets all all elements of the vector to one value
  ///@param count the new size of the vector
  void assign(size_type count, const_reference value)
  {
    if(count <= m_capacity)
    {
      for(size_t i = 0; i<count; i++)
      {
        m_data[i] = value;
      }  
    }

    else{

    delete[] m_data;
    
    m_data = new value_type[count];
    
    std::fill(m_data, m_data+count, value);

    m_capacity = count;
    m_end = count;
    }

      m_end = count;
  }
  ///@brief makes all elements of the vector equal to the initializer list
  void assign(const std::initializer_list<T> &ilist)
  {
    size_t count = ilist.size();
    if(count > m_capacity)
    {
      reserve(count);
    }
    int contador=0;
    for(auto a: ilist){
      m_data[contador]=a;
      contador++;
    }
    m_end = count;
    //ilist é a mesma coisa que {1, 2, 3, 4, 5}
  }
  ///@brief sets all all elements of the vector to the defined range [first, last)
  ///@tparam InputItr the template for an iterator
  ///@param first beginning of the range you want to insert in the vector
  ///@param last the end of the range you want to insert in the vector 
  template <typename InputItr> void assign(InputItr first, InputItr last)
  {
    size_t count = last - first;
    if(count <= m_capacity)
    {
      for(size_t i = 0; i<count; i++)
      {
        m_data[i] = *(first+i);
      }  
    }
    else
    {  delete[] m_data;
      int tamanhosla = std::distance(first, last);
      m_data = new value_type[(tamanhosla)];

      std::copy(first, last, m_data);
      
      m_capacity = tamanhosla;
      m_end = tamanhosla;
    }


    m_end = count;
  }

  ///@brief erases all elements of the vector in a given range [first, last)
  ///@param first the iterator to the beginning of the range you want to erase
  ///@param last an iterator to the end of the range you want to erase
  iterator erase(iterator first, iterator last)
  {
  
    iterator runner, fin, realend;
    size_t dist = last-first;
    
    runner = first;
    
    fin = last;
    //         |  |
    // [ 1, 2, 3, 4, 5 ]
    realend = end();
     
    while (fin != realend)  
    {
      *runner++ = *(fin++);
    }
    

    m_end-=dist;

    return first;
  }
  ///@brief erases all elements of the vector in a given range [first, last)
  ///@param first the const iterator to the beginning of the range you want to erase
  ///@param last an const iterator to the end of the range you want to erase
  iterator erase(const_iterator first, const_iterator last)
  {
     iterator runner, fin, realend;
    size_t dist = last-first;
    
    runner = first;
    
    fin = last;
    //         |  |
    // [ 1, 2, 3, 4, 5 ]
    realend = end();
     
    while (fin != realend)  
    {
      *runner++ = *(fin++);
    }
    

    m_end-=dist;

    return first;
  }
  ///@brief erases the element in the given position of the vector
  iterator erase(const_iterator pos)
  {
    erase(pos, pos+1);
    return pos;
  }
  ///@brief erases the element in the given position of the vector
  iterator erase(iterator pos)
  {
    erase(pos, pos+1);
    return pos;
  }

  // [V] Element access
  ///@brief acessess the last element of the vector
  const_reference back() const 
  {
    if(m_end == 0)
    { 
      throw std::out_of_range("Cannot access front: container is empty.");
    }
    
    return m_data[m_end-1];
  }
  ///@brief acessess the first element of the vector
  const_reference front() const {
    if(m_end == 0)
    { 
      throw std::out_of_range("Cannot access front: container is empty.");
    }

    return m_data[0];
    }
  
  ///@brief acessess the last element of the vector
  reference back()
  {
    if(m_end == 0)
    { 
      throw std::out_of_range("Cannot access front: container is empty.");
    }
    return m_data[m_end-1];
  }
  ///@brief acessess the first element of the vector
  reference front() {
    if(m_end == 0)
    { 
      throw std::out_of_range("Cannot access front: container is empty.");
    }

    return m_data[0];
  }

  const_reference operator[](size_type pos) const {return m_data[pos];}

  reference operator[](size_type pos){ return m_data[pos];}
  /// @brief Takes the data from an index in the array.
  /// @param pos Index to be searched.
  /// @return The data in a given index in 
  const_reference at(size_type pos) const {
    if(pos>=m_end){
      throw std::out_of_range("Invalid position in the vector");
    }
    else
    {
      return m_data[pos];
    }
  }
  /// @brief Takes the data from an index in the array.
  /// @param pos Index to be searched.
  /// @return The data in a given index in the array.
  reference at(size_type pos)
  {
    if(pos>=m_end)
    {
      throw std::out_of_range("Invalid position in the vector");
    }
    else
    {
      return m_data[pos];
    } 
  }
  
  /// @brief Returns a pointer to the vector's array.
  /// @return Pointer to the beginning of the vector's array.
  pointer data() { return m_data; }
  const_reference data() const { return m_data; };

  // [VII] Friend functions.
  friend std::ostream &operator<<(std::ostream &os, const vector<T> &vec) {
    // O que eu quero imprimir???
    os << "{ ";
    for (auto i{0U}; i < vec.m_capacity; ++i) {
      if (i == vec.m_end)
      {
        os << "| ";
      }
      os << vec.m_data[i] << " ";
    }
    os << "}, m_end=" << vec.m_end << ", m_capacity=" << vec.m_capacity;
    return os;
  }

  /// @brief Swaps the contents of two vector.
  /// @param first The first vector to be swapped.
  /// @param second The vector it's being swapped with.
  friend void swap(vector<T> &first, vector<T> &second) noexcept {
    // enable ADL
    using std::swap;

    // Swap each member of the class.
    swap(first.m_end, second.m_end);
    swap(first.m_capacity, second.m_capacity);
    swap(first.m_data, second.m_data);
}

private:
  [[nodiscard]] bool full() const {return m_end==m_capacity;}
  pointer m_data;
  size_type m_end = 0;
  size_type m_capacity = 0;
  
};

// [VI] Operators
template <typename T> bool operator!=(const vector<T> &LHS, const vector<T> &RHS)
{
  if(LHS.size() != RHS.size()) return true;
  
  for (int i=0; i<LHS.size(); ++i)
  {
    if(LHS[i] != RHS[i])
    {
      return true;
    }
  }
  return false;
}
template <typename T> bool operator==(const vector<T> &LHS, const vector<T> &RHS)
{
  return !(LHS!=RHS);
}

}; // namespace sc.

#endif
