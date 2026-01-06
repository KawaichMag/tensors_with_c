#pragma once

template <typename T>
class sized_tuple {
    private:
        T* data_;
        size_t length_;

    public:
        sized_tuple();
        sized_tuple(T* src, size_t n);
        sized_tuple(const sized_tuple<T>& other);
        ~sized_tuple();

        size_t length() const { return length_; }

        T operator[](size_t index) {
            if (index >= length_) {
                throw "Out of bounds";
            } else {
                return *(data_ + index * sizeof(T));
            }
        }

        T* begin() { return data_; }
        T* end() { return data_ + length_; }

        T* begin() const { return data_; }
        T* end() const { return data_ + length_; }

        T& at(size_t index) {
            if (index >= length_)
                throw std::out_of_range("Out of bounds");
            return data_[index];
        }

        const T& at(size_t index) const {
            if (index >= length_)
                throw std::out_of_range("Out of bounds");
            return data_[index];
        }

        const sized_tuple<T> slice (int from, int to) const {
            if (to < 0) {
                to = length_ + to + 1;
            }
            return sized_tuple<T>{data_ + from, (size_t)(to - from)};
        }

        template <typename U>
        friend std::ostream& operator<<(std::ostream& os, const sized_tuple<U> &obj);
};

template <typename T>
sized_tuple<T>::sized_tuple() {
    data_ = nullptr;
    length_ = 0;
}

template <typename T>
sized_tuple<T>::sized_tuple(T* src, size_t n) {
    data_ = new T[n];
    length_ = n;
    std::copy(src, src + n, data_);
}

template <typename T>
sized_tuple<T>::sized_tuple(const sized_tuple<T>& other) {
    data_ = new T[other.length()];
    length_ = other.length();
    std::copy(other.begin(), other.begin() + other.length(), data_);
}

template <typename T>
sized_tuple<T>::~sized_tuple() {
    delete data_;
}

template <typename T>
std::ostream& operator<<(std::ostream& os, const sized_tuple<T> &obj) {
    os << "[";
    for (T* itr = obj.begin(); itr != obj.end(); itr++) {
        if (itr + 1 == obj.end()) {
            os << *itr;
            break;
        }
        os << *itr << ", ";
    }
    os << "]";

    return os;
};