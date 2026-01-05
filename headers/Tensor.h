#pragma once

#include "utilities.h"

class Tensor {
    private:
        float* data_;
        const sized_tuple<int>* stride_;
        const sized_tuple<int>* shape_;
    public:
        Tensor(float* data, const size_t length, const sized_tuple<int>* shape);
        ~Tensor();

        const sized_tuple<int>* stride() const;
        const sized_tuple<int>* shape() const;

        friend std::ostream& operator<<(std::ostream& os, const Tensor &obj);
};