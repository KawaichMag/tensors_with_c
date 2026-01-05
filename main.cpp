#include <iostream>
#include "Tensor.h"

int main(int argc, char const *argv[]) {
    
    std::cout << "Hello World" << std::endl;

    // [[1, 2, 3],
    //  [4, 5, 6],
    //  [7, 8, 9]]

    // [[[1, 3], [2, 5]], [[1, 2], [3, 4]], [[5, 3], [1, 2]]]

    float data[12] = {1, 3, 2, 5, 1, 2, 3, 4, 5, 3, 1, 2};
    int shape[3] = {3, 2, 2};

    const sized_tuple<int> tensor_shape{shape, 3};

    Tensor my_tensor{data, 12, &tensor_shape};

    std::cout << "Shape: " << *my_tensor.shape() << std::endl;
    std::cout << "Stride: " << *my_tensor.stride() << std::endl;

    return 0;
}
