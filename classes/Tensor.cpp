#include <iostream>

#include "Tensor.h"
#include "utilities.h"

Tensor::Tensor(float* data, const size_t length, const sized_tuple<int>* shape) {
    data_ = new float[length];
    memcpy(data_, data, length * sizeof(float));

    shape_ = shape;

    int temp[shape->length()];
    temp[shape->length() - 1] = 1;

    for (int i = shape->length() - 2; i >= 0; i--) {
        temp[i] = temp[i + 1] * shape->at(i);
    }

    stride_ = new sized_tuple<int>{temp, shape->length()};
}

Tensor::~Tensor() {
    delete data_;
}

const sized_tuple<int>* Tensor::stride() const {
    return stride_;
}

const sized_tuple<int>* Tensor::shape() const {
    return shape_;
}

std::ostream& operator<<(std::ostream& os, const Tensor &obj) {
    return os;
}