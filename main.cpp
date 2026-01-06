#include <iostream>
#include "Tensor.h"

int main(int argc, char const *argv[]) {
    
    std::cout << "Hello World" << std::endl;

    // [[1, 2, 3],
    //  [4, 5, 6],
    //  [7, 8, 9]]

    // [[[1, 3], [2, 5]], [[1, 2], [3, 4]], [[5, 3], [1, 2]]]

    // float data[12] = {1, 3, 2, 5, 1, 2, 3, 4, 5, 3, 1, 2};
    // size_t shape[3] = {3, 2, 2};

    // const sized_tuple<size_t> tensor_shape{shape, 3};

    // Tensor my_tensor{data, 12, &tensor_shape};

    // std::cout << "Shape: " << *my_tensor.shape() << std::endl;
    // std::cout << "Stride: " << *my_tensor.stride() << std::endl;

    // Tensor subtensor = my_tensor[2];

    // std::cout << "Shape: " << *subtensor.shape() << std::endl;
    // std::cout << "Stride: " << *subtensor.stride() << std::endl;

    // std::cout << my_tensor << std::endl;

    float data[12] = {1, 2, 3, 4, 5, 6, 1, 2, 3, 4, 5, 6};
    size_t shape[3] = {3, 2, 2};

    const sized_tuple<size_t> tensor_shape{shape, 3};

    Tensor my_tensor{data, 12, tensor_shape};
    
    std::cout << "Shape: " << my_tensor.shape() << "\nStride: " << my_tensor.stride() << "\nData:" << my_tensor << std::endl;

    std::cout << "Indexed Data: " << my_tensor[2][0] << std::endl;

    return 0;
}
