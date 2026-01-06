#pragma once

#include "utilities.h"

class Tensor {
    private:
        float* data_;
        const sized_tuple<size_t> stride_;
        const sized_tuple<size_t> shape_;
    public:
        Tensor(float* data, const size_t length, const sized_tuple<size_t> &shape);
        ~Tensor();

        const sized_tuple<size_t> &stride() const;
        const sized_tuple<size_t> &shape() const;

        friend std::ostream& operator<<(std::ostream& os, const Tensor &obj);
        Tensor operator[](size_t index);
        Tensor operator[](size_t index) const;
};