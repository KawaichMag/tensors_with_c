#pragma once

template <typename T>
class sized_tuple {
    private:
        T* data;
        size_t length_;

    public:
        sized_tuple(T* src, size_t n);

        size_t length() const { return length_; }

        T operator[](size_t index) {
            if (index >= length_) {
                throw "Out of bounds";
            } else {
                return *(data + index * sizeof(T));
            }
        }

        T* begin() { return data; }
        T* end() { return data + length_; }

        T* begin() const { return data; }
        T* end() const { return data + length_; }

        T& at(size_t index) {
            if (index >= length_)
                throw std::out_of_range("Out of bounds");
            return data[index];
        }

        const T& at(size_t index) const {
            if (index >= length_)
                throw std::out_of_range("Out of bounds");
            return data[index];
        }

        template <typename U>
        friend std::ostream& operator<<(std::ostream& os, const sized_tuple<U> &obj);
};

template <typename T>
sized_tuple<T>::sized_tuple(T* src, size_t n) {
    data = new T[n];
    length_ = n;
    std::copy(src, src + n, data);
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