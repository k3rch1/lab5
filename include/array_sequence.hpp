#pragma once

#include <initializer_list>
#include <utility>
#include <concepts>
#include <ranges>
#include "sequence.hpp"
#include "dynamic_array.hpp"

template<class T>
class array_sequence : public sequence<T> {
private:
    dynamic_array<T> items;
    size_t size_ = 0;

    void reserve(size_t new_capacity);
    void ensure_capacity();
public:
    using value_type = T;
    using size_type = std::size_t;
    using difference_type = std::ptrdiff_t;

    using reference = T&;
    using const_reference = const T&;

    using iterator = typename dynamic_array<T>::iterator;
    using const_iterator = typename dynamic_array<T>::const_iterator;

    array_sequence() = default;
    explicit array_sequence(size_t count);
    array_sequence(const T* items, size_t count);
    array_sequence(std::initializer_list<T> init);

    array_sequence(const dynamic_array<T>& data);
    array_sequence(dynamic_array<T>&& data);

    array_sequence(const array_sequence& other) = default;
    array_sequence(array_sequence&& other) noexcept : items(std::move(other.items)), size_(std::exchange(other.size_, 0)) {}

    bool operator==(const array_sequence<T>& other) const;
    bool operator!=(const array_sequence<T>& other) const;

    bool operator<(const array_sequence<T>& other) const;

    ~array_sequence() override = default;

    array_sequence& operator=(const array_sequence&) = default;
    array_sequence& operator=(array_sequence&&) noexcept;
    
    size_t size() const noexcept override;
    bool empty() const noexcept override;

    T& front() override;
    const T& front() const override;

    T& back() override;
    const T& back() const override;

    T& operator[](size_t index) override;
    const T& operator[](size_t index) const override;

    T& get(size_t index) override;
    const T& get(size_t index) const override;

    void set(size_t index, const T& value) override;
    void set(size_t index, T&& value) override;

    void append(const T& value) override;
    void append(T&& value) override;

    void prepend(const T& value) override;
    void prepend(T&& value) override;

    void insert(size_t index, const T& value) override;
    void insert(size_t index, T&& value) override;

    void remove(size_t index) override;

    void push_back(const T& value);
    void push_back(T&& value);

    void pop_back();

    void clear() override;

    array_sequence<T> slice(size_t start, size_t end) const;
    array_sequence<T> operator()(size_t start, size_t end) const;

    auto begin() const noexcept;
    auto begin() noexcept;

    auto end() const noexcept;
    auto end() noexcept;

    template<std::invocable<T> F>
    auto map(F func) const;

    template<std::predicate<T> P>
    array_sequence<T> filter(P pred) const;

    template<class U, class F>
    requires std::invocable<F, U, T>
    U reduce(F func, U init) const;

    template<class U>
    array_sequence<std::pair<T, U>> zip(const array_sequence<U>& other) const;

    template<std::ranges::sized_range R>
    requires std::constructible_from<T, std::ranges::range_reference_t<R>>
    explicit array_sequence(R&& range);
};

template<class T>
array_sequence<T>::array_sequence(size_t count) : items(count), size_(count) {}

template<class T>
array_sequence<T>::array_sequence(const T* items, size_t count) : items(items, count), size_(count) {}

template<class T>
array_sequence<T>::array_sequence(std::initializer_list<T> init) : items(init), size_(init.size()) {}

template<class T>
array_sequence<T>::array_sequence(const dynamic_array<T>& data) : items(data), size_(data.size()) {}

template<class T>
array_sequence<T>::array_sequence(dynamic_array<T>&& data) : items(std::move(data)), size_(items.size()) {}

template<class T>
size_t array_sequence<T>::size() const noexcept {
    return size_;
}

template<class T>
bool array_sequence<T>::empty() const noexcept {
    return size_ == 0;
}

template<class T>
T& array_sequence<T>::front() {
    return items.get(0);
}

template<class T>
const T& array_sequence<T>::front() const {
    return items.get(0);
}

template<class T>
T& array_sequence<T>::back() {
    return items.get(size_ - 1);
}

template<class T>
const T& array_sequence<T>::back() const {
    return items.get(size_ - 1);
}

template<class T>
T& array_sequence<T>::operator[](size_t index) {
    return items[index];
}

template<class T>
const T& array_sequence<T>::operator[](size_t index) const {
    return items[index];
}

template<class T>
T& array_sequence<T>::get(size_t index) {
    if (index >= size_) throw std::out_of_range("out of range");
    return items.get(index);
}

template<class T>
const T& array_sequence<T>::get(size_t index) const {
    if (index >= size_) throw std::out_of_range("out of range");
    return items.get(index);
}

template<class T>
void array_sequence<T>::set(size_t index, const T& value) {
    if (index >= size_) throw std::out_of_range("out of range");
    items.set(index, value);
}

template<class T>
void array_sequence<T>::set(size_t index, T&& value) {
    if (index >= size_) throw std::out_of_range("out of range");
    items.set(index, std::move(value));
}

template<class T>
void array_sequence<T>::append(const T& value) {
    if (size_ == items.size()) {
        T temp(value);
        ensure_capacity();
        items.set(size_, std::move(temp));
    } else items.set(size_, value);

    ++size_;
}

template<class T>
void array_sequence<T>::append(T&& value) {
    if (size_ == items.size()) {
        T temp(std::move(value));
        ensure_capacity();
        items.set(size_, std::move(temp));
    } else items.set(size_, std::move(value));

    ++size_;
}

template<class T>
void array_sequence<T>::prepend(const T& value) {
    insert(0, value);
}

template<class T>
void array_sequence<T>::prepend(T&& value) {
    insert(0, std::move(value));
}

template<class T>
void array_sequence<T>::insert(size_t index, const T& value) {
    if (index > size_) throw std::out_of_range("out of range");

    T temp(value);
    ensure_capacity();

    for (size_t i = size_; i > index; --i) items.set(i, std::move(items[i - 1]));

    items.set(index, std::move(temp));
    ++size_;
}

template<class T>
void array_sequence<T>::insert(size_t index, T&& value) {
    if (index > size_) throw std::out_of_range("out of range");

    T temp(std::move(value));
    ensure_capacity();

    for (size_t i = size_; i > index; --i) items.set(i, std::move(items[i - 1]));

    items.set(index, std::move(temp));
    ++size_;
}

template<class T>
void array_sequence<T>::remove(size_t index) {
    if (index >= size_) throw std::out_of_range("out of range");
    T removed(std::move(items[index]));

    for (size_t i = index; i + 1 < size_; ++i) items.set(i, std::move(items[i + 1]));

    --size_;
}

template<class T>
void array_sequence<T>::clear() {
    items.resize(0);
    size_ = 0;
}

template<class T>
array_sequence<T> array_sequence<T>::slice(size_t start, size_t end) const {
    if (start > end || end > size_) throw std::out_of_range("out of range");

    array_sequence<T> result(end - start);
    for (size_t i = start; i < end; ++i) result.set(i - start, items[i]);

    return result;
}

template<class T>
array_sequence<T> array_sequence<T>::operator()(size_t start, size_t end) const {
    return slice(start, end);
}

template<class T>
auto array_sequence<T>::begin() noexcept {
    return items.begin();
}

template<class T>
auto array_sequence<T>::begin() const noexcept {
    return items.begin();
}

template<class T>
auto array_sequence<T>::end() noexcept {
    return size_ == 0 ? items.begin() : items.begin() + size_;
}

template<class T>
auto array_sequence<T>::end() const noexcept {
    return size_ == 0 ? items.begin() : items.begin() + size_;
}

template<class T>
template<std::invocable<T> F>
auto array_sequence<T>::map(F func) const {
    using U = decltype(func(std::declval<T>()));
    array_sequence<U> result(size());

    for (size_t i = 0; i < size_; ++i) result.set(i, func(items[i]));

    return result;
}

template<class T>
template<std::predicate<T> P>
array_sequence<T> array_sequence<T>::filter(P pred) const {
    array_sequence<T> result;

    for (auto el : *this)
        if (pred(el))
            result.append(el);

    return result;
}

template<class T>
template<class U, class F>
requires std::invocable<F, U, T>
U array_sequence<T>::reduce(F func, U init) const {
    U result = std::move(init);

    for (auto el : *this)
        result = func(result, el);

    return result;
}

template<class T>
template<class U>
array_sequence<std::pair<T, U>> array_sequence<T>::zip(const array_sequence<U>& other) const {
    if (size() != other.size())
        throw std::invalid_argument("size mismatch");
    array_sequence<std::pair<T, U>> result;

    for (size_t i = 0; i < size(); ++i)
        result.append({(*this)[i], other[i]});

    return result;
}

template<class T, class U>
std::pair<array_sequence<T>, array_sequence<U>> unzip(const array_sequence<std::pair<T, U>>& seq) {
    array_sequence<T> first(seq.size());
    array_sequence<U> second(seq.size());

    for (size_t i = 0; i < seq.size(); ++i) {
        first.set(i, seq[i].first);
        second.set(i, seq[i].second);
    }

    return {std::move(first), std::move(second)};
}

template<class T>
bool array_sequence<T>::operator==(const array_sequence<T>& other) const {
    if (size_ != other.size_) return false;

    for (size_t i = 0; i < size_; ++i)
        if (items[i] != other.items[i])
            return false;

    return true;
}

template<class T>
bool array_sequence<T>::operator!=(const array_sequence<T>& other) const {
    return !(*this == other);
}

template<class T>
template<std::ranges::sized_range R>
requires std::constructible_from<T, std::ranges::range_reference_t<R>>
array_sequence<T>::array_sequence(R&& range) : items(static_cast<size_t>(std::ranges::size(range))), size_(static_cast<size_t>(std::ranges::size(range))) {
    size_t i = 0;

    for (auto&& el : range) items.set(i++, std::forward<decltype(el)>(el));
}

template<class T>
void array_sequence<T>::reserve(size_t new_capacity) {
    if (new_capacity > items.size()) items.resize(new_capacity);
}

template<class T>
void array_sequence<T>::ensure_capacity() {
    if (size_ < items.size()) return;
    size_t new_capacity = items.size() == 0 ? 1 : items.size() * 2;

    if (new_capacity <= items.size()) throw std::length_error("array_sequence capacity overflow");
    reserve(new_capacity);
}

template<class T>
array_sequence<T>& array_sequence<T>::operator=(array_sequence<T>&& other) noexcept {
    if (this != &other) {
        items = std::move(other.items);
        size_ = std::exchange(other.size_, 0);
    }

    return *this;
}

template<class T>
void array_sequence<T>::push_back(const T& value) {
    append(value);
}

template<class T>
void array_sequence<T>::push_back(T&& value) {
    append(std::move(value));
}

template<class T>
void array_sequence<T>::pop_back() {
    if (empty()) throw std::out_of_range("pop_back from empty array_sequence");

    remove(size_ - 1);
}

template<class T>
bool array_sequence<T>::operator<(const array_sequence<T>& other) const {
    for (size_t i = 0; i < size_ && i < other.size_; ++i) {
        if (items[i] < other.items[i]) return true;
        if (other.items[i] < items[i]) return false;
    }

    return size_ < other.size_;
}