#include <iostream>

#include "Tensor.h"
#include "utilities.h"

const sized_tuple<size_t> calc_stride(const sized_tuple<size_t>& shape) {
    size_t temp[shape.length()];
    temp[shape.length() - 1] = 1;

    for (int i = shape.length() - 1; i >= 0; i--) {
        temp[i - 1] = temp[i] * shape.at(i);
    }

    return sized_tuple<size_t>{temp, shape.length()};
}

Tensor::Tensor(float* data, const size_t length, const sized_tuple<size_t>& shape)
    : shape_(shape),
    stride_(calc_stride(shape))
{
    data_ = (float*)malloc(length * sizeof(float));
    memcpy(data_, data, length * sizeof(float));
}

Tensor::~Tensor() {
    free(data_);
}

const sized_tuple<size_t>& Tensor::stride() const {
    return stride_;
}

const sized_tuple<size_t>& Tensor::shape() const {
    return shape_;
}

std::ostream& operator<<(std::ostream& os, const Tensor &obj) {
    os << "[";
    int dlength = obj.shape().at(0);
    int dim = obj.shape().length();
    
    if (dim == 1) {
        for (size_t i = 0; i < dlength; i++) {
            if (i != dlength - 1) {
                os << obj.data_[i] << ", ";
            } else {
                os << obj.data_[i];
            }
            
        }
    } else {
        for (size_t i = 0; i < dlength; i++) {
            if (i != dlength - 1) {
                os << obj[i] << ", ";
            } else {
                os << obj[i];
            }
        }
    }
    
    os << "]";
    
    return os;
}

Tensor Tensor::operator[](size_t index) {
    float* new_data = new float[stride_.at(0)];
    memcpy(new_data, data_ + index * stride_.at(0), stride_.at(0) * sizeof(float));
    const sized_tuple<size_t> new_shape = shape_.slice(1, -1);
    return Tensor{new_data, stride_.at(0), new_shape};
}

Tensor Tensor::operator[](size_t index) const {
    float* new_data = new float[stride_.at(0)];
    memcpy(new_data, data_ + index * stride_.at(0), stride_.at(0) * sizeof(float));
    const sized_tuple<size_t> new_shape = shape_.slice(1, -1);
    return Tensor{new_data, stride_.at(0), new_shape};
}