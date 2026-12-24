#pragma once
#include "iterators.h"
#include "allocator.h"
#include <cstddef>
#include <ranges>
#include <iterator>
#include <concepts>
#include <type_traits>



template<typename T, bool Extendable = false, typename Allocator = std::allocator<T>>
class circular_buffer {
public:
    using value_type = T;
    using size_type = std::size_t;
    using difference_type = std::ptrdiff_t;
    using allocator_type = Allocator;

    using reference = T&;
    using const_reference = const T&;
    using pointer = T*;
    using const_pointer = const T*;

    using iterator = iterator<T>;
    using const_iterator = const_iterator<T>;

    using reverse_iterator = reverse_iterator<iterator>;
    using const_reverse_iterator = const_reverse_iterator<const_iterator>;

    using alloc_traits = std::allocator_traits<Allocator>;

private:
    pointer data_ = nullptr;
    size_type size_ = 0;
    size_type capacity_ = 0;

    size_t first_ = 0;

    Allocator allocator_;

    

    bool is_equal(const_iterator st1, 
                  const_iterator fin1,
                  const_iterator st2) const {
        while (st1 != fin1) {
            if (*st1 != *st2) return false;
            ++st1;
            ++st2;
        }
        return true;
    }

    void copy(iterator frst, iterator lst, iterator res) {
        while (frst != lst) {
            alloc_traits::construct(allocator_, &*res, *frst);
            ++res;
            ++frst;
        }   
    }
    void reallocate() {
        if (size_ < capacity_ || !Extendable) return ;
        if (size_ >= capacity_) {

            iterator data_first = begin();
            iterator data_last = end();

            size_type new_capacity = capacity_ < 4 ? 4 : capacity_ * 2;
            
            pointer new_data = allocator_.allocate(new_capacity);
            size_t new_size = size_;

            iterator new_data_first = iterator(0, new_data, new_data, new_capacity);
            copy(data_first, data_last, new_data_first);
            
            clear();
            if (data_ && capacity_ != 0) {
                allocator_.deallocate(data_, capacity_); 
            }

            data_ = new_data;
            size_ = new_size;
            capacity_ = new_capacity;
            first_ = 0;
        }
    }
    void reallocate(size_t new_size) {
        if (new_size > capacity_) {

            iterator data_first = begin();
            iterator data_last = end();

            size_t cur_size = size_;
            pointer new_data = allocator_.allocate(new_size);

            iterator new_data_first = iterator(0, new_data, new_data, new_size);
            copy(data_first, data_last, new_data_first);
            
            clear();
            if (data_ && capacity_ != 0) {
                allocator_.deallocate(data_, capacity_); 
            }
            size_ = cur_size;
            data_ = new_data;
            capacity_ = new_size;
            first_ = 0;
        }
    }

    size_t last_position() const {
        if (capacity_ == 0) return 0;
        return ((first_ + size_ - 1) % capacity_);
    }
    size_t push_back_position() const {
        if (capacity_ == 0) return 0;
        return ((first_ + size_) % capacity_);
    }
    
public:
    circular_buffer() = default;

    circular_buffer(size_t capacity, const allocator_type& allocator = Allocator()) 
    : capacity_(capacity), allocator_(allocator) {
        data_ = allocator_.allocate(capacity);
    }

    circular_buffer(const circular_buffer& other) {
        size_ = other.size_;
        capacity_ = other.capacity_;

        data_ = allocator_.allocate(capacity_);

        for (size_t i = 0; i < size_; ++i) {
            alloc_traits::construct(allocator_, data_ + i, other[i]);
        }
    }

    circular_buffer(size_type n, const value_type& value) {
        data_ = allocator_.allocate(n);
        size_ = n;
        capacity_ = n;
        first_ = 0;
        for (size_t i = 0; i < size_; ++i) {
            alloc_traits::construct(allocator_, data_ + i, value);
        }
    }

    template<typename InputIter>
        requires (std::input_iterator<InputIter>)
    circular_buffer(InputIter first, InputIter last) {
        circular_buffer<T, true, Allocator> temp;
        while (first != last) {
            temp.push_back(*first);
            ++first;
        }

        capacity_ = temp.size();
        data_ = allocator_.allocate(capacity_);
        for (size_type i = 0; i < temp.size(); ++i) {
            push_back(temp[i]);
        }
    }

    circular_buffer(std::initializer_list<value_type> list) 
    : circular_buffer(list.begin(), list.end()) {}

    
    explicit circular_buffer(const allocator_type& allocator) : allocator_(allocator) {}
        
    circular_buffer(circular_buffer&& other, const allocator_type& alloc) {}
    
    circular_buffer& operator=(const circular_buffer& other) {
        if (this != &other) {
            circular_buffer temp = other;
            swap(temp);
        }
        return *this;
    }

    circular_buffer& operator=(std::initializer_list<value_type> list) {
        assign(list.begin(), list.end());
        return *this;
    }

    ~circular_buffer() {
        clear();
        
        if (data_ && capacity_ != 0) {
            allocator_.deallocate(data_, capacity_); 
        }
    }

    
    allocator_type get_allocator() const {
        return allocator_;
    }


    iterator begin() {
        return iterator(0, data_ + first_, data_, capacity_);
    }

    iterator end() {
        return iterator(size_, data_ + first_, data_, capacity_);
    }

    const_iterator begin() const {
        return const_iterator(0, data_ + first_, data_, capacity_);
    }

    const_iterator end() const {
        return const_iterator(size_, data_ + first_, data_, capacity_);
    }

    const_iterator cbegin() const {
        return const_cast<const circular_buffer&>(*this).begin();
    }

    const_iterator cend() const {
        return const_cast<const circular_buffer&>(*this).end();
    }


    reverse_iterator rbegin() {
        return reverse_iterator(end());
    }

    reverse_iterator rend() {
        return reverse_iterator(begin());
    }

    const_reverse_iterator rbegin() const {
        return const_reverse_iterator(end());
    }

    const_reverse_iterator rend() const {
        return const_reverse_iterator(begin());
    }

    const_reverse_iterator crbegin() const {
        return const_cast<const circular_buffer&>(*this).rbegin();
    }

    const_reverse_iterator crend() const {
        return const_cast<const circular_buffer&>(*this).rend();
    }


    friend bool operator==(const circular_buffer& lhs, const circular_buffer& rhs) {
        return (lhs.size_ == rhs.size_ && lhs.is_equal(lhs.cbegin(), lhs.cend(), rhs.cbegin()));
    }

    friend bool operator!=(const circular_buffer& lhs, const circular_buffer& rhs) {
        return !(lhs == rhs);
    }


    void swap(circular_buffer& other) {
        std::swap(size_, other.size_);
        std::swap(capacity_, other.capacity_);
        std::swap(data_, other.data_);
        std::swap(first_, other.first_);
        if (alloc_traits::propagate_on_container_swap::value) {
            std::swap(allocator_, other.allocator_);
        }
    }

    friend void swap(circular_buffer& lhs, circular_buffer& rhs) {
        lhs.swap(rhs);
    }


    size_type size() const {
        return size_;
    }

    size_type max_size() const {
        return capacity_;
    }

    bool empty() const {
        return begin() == end();
    }

    iterator erase(const_iterator dest_first, const_iterator dest_last) {
        auto source_first = dest_last;
        auto source_last = end();

        size_t first_element_offset = dest_first - begin();
        size_t pos_to_wright = first_element_offset;
        while (source_first != source_last) {
            alloc_traits::destroy(allocator_, &*dest_first);
            alloc_traits::construct(allocator_, data_ + (first_ + pos_to_wright) % capacity_, *source_first);
            ++source_first;
            ++dest_first;
            ++pos_to_wright;
        }
        while (dest_first != source_last) {
            --size_;
            alloc_traits::destroy(allocator_, &*dest_first);
            ++dest_first;
            ++pos_to_wright;
        }
        return begin() + first_element_offset;
    }

    iterator erase(const_iterator pos) {
        return erase(pos, pos + 1);
    }


    void resize(size_type new_size, const value_type& new_value = value_type()) {
        if (new_size == size_) {
            return ;
        } else if (new_size > size_) {
            auto it = insert(cend(), new_size - size_, new_value);
        } else {
            auto it = erase(begin() + new_size, end());
        }
    }


    iterator insert(const_iterator insertion_position, const_reference value) {
        return insert(insertion_position, static_cast<size_type>(1), value);
    }


    iterator insert(const_iterator insertion_position, size_type inserted_size, const_reference value) {
        size_type pos_to_insert = insertion_position - cbegin();

        if (size_ + inserted_size) {
            size_type new_capacity = std::max(size_ + inserted_size, capacity_);
            pointer new_data = allocator_.allocate(new_capacity);
            size_type new_size = 0;

            while (new_size != pos_to_insert) {
                alloc_traits::construct(allocator_, new_data + new_size, *(begin() + new_size));
                ++new_size;
            }

            for (size_type i = 0; i < inserted_size; ++i) {
                alloc_traits::construct(allocator_, new_data + new_size, value);
                ++new_size;
            }

            for (size_t i = pos_to_insert; i < size_; ++i) {
                alloc_traits::construct(allocator_, new_data + new_size, *(begin() + i));
                ++new_size;
            }

            clear();
            if (data_ && capacity_ != 0) {
                allocator_.deallocate(data_, capacity_); 
            }

            data_ = new_data;
            size_ = new_size;
            capacity_ = new_capacity;
            first_ = 0;
        } else {
            if (inserted_size != 0) {
                for (size_type offset = inserted_size + size_ - 1; offset >= pos_to_insert + inserted_size; --offset) {
                    size_t dest_index = (first_ + offset) % capacity_;
                    size_t sourse_index = (first_ + offset - inserted_size) % capacity_;

                    if (offset < size_) {
                        alloc_traits::destroy(allocator_, data_ + dest_index);
                    }

                    alloc_traits::construct(allocator_, data_ + dest_index, data_[sourse_index]);

                    if (offset == 0) break;
                }

                if (pos_to_insert + inserted_size != 0) {
                    for (size_type offset = pos_to_insert + inserted_size - 1; offset >= pos_to_insert; --offset) {
                        size_t ins_pos = (first_ + offset) % capacity_;

                        if (offset < size_) {
                            alloc_traits::destroy(allocator_, data_ + ins_pos);
                        }

                        alloc_traits::construct(allocator_, data_ + ins_pos, value);

                        if (offset == 0) break;
                    }
                }
            }

            size_ += inserted_size;
        }
        return begin() + pos_to_insert;

    }


    template<typename InputIter>
        requires (std::input_iterator<InputIter>)
    iterator insert(const_iterator insertion_position, InputIter first, InputIter last) {

        size_type pos_to_insert = insertion_position - cbegin();

        circular_buffer<T, true, Allocator> temp;

        while (first != last) {
            temp.push_back(*first);
            ++first;
        }

        size_type inserted_size = temp.size();

        if (size_ + inserted_size) {
            size_type new_capacity = std::max(size_ + inserted_size, capacity_);
            pointer new_data = allocator_.allocate(new_capacity);
            size_type new_size = 0;

            while (new_size != pos_to_insert) {
                alloc_traits::construct(allocator_, new_data + new_size, *(begin() + new_size));
                ++new_size;
            }

            for (size_type i = 0; i < inserted_size; ++i) {
                alloc_traits::construct(allocator_, new_data + new_size, temp[i]);
                ++new_size;
            }


            for (size_t i = pos_to_insert; i < size_; ++i) {
                alloc_traits::construct(allocator_, new_data + new_size, *(begin() + i));
                ++new_size;
            }

            clear();
            if (data_ && capacity_ != 0) {
                allocator_.deallocate(data_, capacity_); 
            }

            data_ = new_data;
            size_ = new_size;
            capacity_ = new_capacity;
            first_ = 0;
        } else {
            if (inserted_size != 0) {
                for (size_type offset = inserted_size + size_ - 1; offset >= pos_to_insert + inserted_size; --offset) {
                    size_t dest_index = (first_ + offset) % capacity_;
                    size_t sourse_index = (first_ + offset - inserted_size) % capacity_;

                    if (offset < size_) {
                        alloc_traits::destroy(allocator_, data_ + dest_index);
                    }

                    alloc_traits::construct(allocator_, data_ + dest_index, data_[sourse_index]);

                    if (offset == 0) break;
                }

                if (pos_to_insert + inserted_size != 0) {
                    size_t index_from_temp = temp.size() - 1;
                    for (size_type offset = pos_to_insert + inserted_size - 1; offset >= pos_to_insert; --offset) {
                        size_t ins_pos = (first_ + offset) % capacity_;

                        if (offset < size_) {
                            alloc_traits::destroy(allocator_, data_ + ins_pos);
                        }

                        alloc_traits::construct(allocator_, data_ + ins_pos, temp[index_from_temp--]);

                        if (offset == 0) break;
                    }
                }
            }

            size_ += inserted_size;
        }
        return begin() + pos_to_insert;
    }

    iterator insert(const_iterator insertion_position, std::initializer_list<value_type> list) {
        return insert(insertion_position, list.begin(), list.end());
    }


    void clear() {
        for (size_t i = 0; i < size_; ++i) {
            alloc_traits::destroy(allocator_, data_ + (first_ + i) % capacity_);
        }
        size_ = 0;
        first_ = 0;
    }
    
    template<typename InputIter>
        requires (std::input_iterator<InputIter>)
    void assign(InputIter first, InputIter last) {
        clear();
        if (data_ && capacity_ != 0) {
            allocator_.deallocate(data_, capacity_);
            data_ = nullptr;
            capacity_ = 0;
        }
        insert(begin(), first, last);
    }

    void assign(std::initializer_list<value_type> list) {
        clear();
        if (data_ && capacity_ != 0) {
            allocator_.deallocate(data_, capacity_); 
            data_ = nullptr;
            capacity_ = 0;
        }
        insert(begin(), list);
    }
    void assign(size_type size, value_type value) {
        clear();
        if (data_ && capacity_ != 0) {
            allocator_.deallocate(data_, capacity_);
            data_ = nullptr;
            capacity_ = 0;
        }
        insert(begin(), size, value);
    }

    
    reference front() {
        if (size_ == 0) {
            throw std::logic_error("Invalid operation front(), becauce buffer is empty");
        }
        return data_[first_];
    }

    const_reference front() const {
        if (size_ == 0) {
            throw std::logic_error("Invalid operation front(), becauce buffer is empty");
        }
        return data_[first_];
    }


    reference back() {
        if (size_ == 0) {
            throw std::logic_error("Invalid operation back(), becauce buffer is empty");
        }
        return data_[last_position()];
    }

    const_reference back() const {
        if (size_ == 0) {
            throw std::logic_error("Invalid operation front(), becauce buffer is empty");
        }
        return data_[last_position()];
    }


    void push_front(const value_type& value) {
        reallocate();
        if (capacity_ == 0) return ;
        first_ = (first_ == 0) ? (capacity_ - 1) : (first_ - 1);

        if (size_ == capacity_) { 
            alloc_traits::destroy(allocator_, data_ + first_);
        }

        alloc_traits::construct(allocator_, data_ + first_, value);
        
        if (size_ != capacity_) { ++size_; }
    }


    void push_back(const value_type&  value) {
        reallocate();
        if (capacity_ == 0) return ;

        if (size_ == capacity_) { 
            alloc_traits::destroy(allocator_, data_ + push_back_position());
            alloc_traits::construct(allocator_, data_ + push_back_position(), value);
            first_ = (first_ + 1) % capacity_;
        } else {
            alloc_traits::construct(allocator_, data_ + push_back_position(), value);
            ++size_;
        }
    }

    

    void pop_front() {
        if (size_ == 0) {
            throw std::logic_error("Invalid operation pop_front(), becauce buffer is empty");
        }

        alloc_traits::destroy(allocator_, data_ + first_);
        first_ = (first_ + 1) % capacity_;
        --size_;
    }

    void pop_back() {
        if (size_ == 0) {
            throw std::logic_error("Invalid operation pop_front(), becauce buffer is empty");
        }

        alloc_traits::destroy(allocator_, data_ + last_position());
        --size_;
    }

    reference operator[](size_type position) {
        return *(begin() + position);
    }

    const_reference operator[](size_type position) const {
        return *(begin() + position);
    }


    reference at(size_type position) {
        if (position >= size_) {
            throw std::out_of_range("Position out of range");
        }
        return *(begin() + position);
    }
    const_reference at(size_type position) const {
        if (position >= size_) {
            throw std::out_of_range("Position out of range");
        }
        return *(cbegin() + position);
    }


    friend std::ostream& operator<<(std::ostream& os, const circular_buffer& cb) {
        os << "[";
        if (!cb.empty()) {
            os << cb[0];
        }
        for (size_t i = 1; i < cb.size(); ++i) {
            os << ", " << cb[i];
        }
        os << "]\n";
        return os;
    }
};