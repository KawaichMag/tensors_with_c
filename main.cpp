#include <iostream>
#include <vector>
#include <string>
#include <cstring>

using std::vector, std::string;

class MArray
{
private:
    float* data_;
    int* shape_;
public:
    MArray(string data);
    ~MArray();
};

MArray::MArray(string data)
{
    // data.
}

MArray::~MArray()
{
}

char func_chars[4] = {'[', ']', ','};

template <typename T>
bool includes(T* array, size_t a_size, T value) {
    bool present = false;

    for (T* i = array; i < (array + a_size); i++) {
        if (value == *i) {
            present = true;
            break;
        };
    };

    return present;
}

template <typename T>
struct sized_array {
    T* data;
    size_t length;

    sized_array(T* array, size_t size) {
        data = array;
        length = size;
    }
};

template <typename T>
sized_array<T> reduce_array(T* large_array, size_t floor) {
    T new_array[floor];

    for (size_t i = 0; i < floor; i++) {
        new_array[i] = large_array[i];
    }

    return sized_array<T>{new_array, floor};
}

sized_array<int> parse_shape(string data) {
    char* char_buff = static_cast<char*>(std::calloc(100, sizeof(char)));
    size_t buff_idx = 0;

    int shape_holder[18] = {};
    size_t shape_idx = 0;

    float parsed_floats[10000] = {};
    size_t floats_idx = 0;

    int open_bracets = 0;
    int add_open_bracets = 0;
    int commas = 0;

    for (char c: data) {
        switch (c) {
            case '[':
                if (commas == 0) {
                    open_bracets++;
                } else {
                    add_open_bracets++;
                }
                break;

            case ']':
                if (add_open_bracets > 0) {
                    add_open_bracets--;
                } else {
                    open_bracets--;
                    shape_holder[shape_idx] = commas + 1;
                    shape_idx++;
                    commas = 0;
                }
                break;

            case ',':
                if (add_open_bracets == 0) {
                    commas++;
                }
                if (buff_idx != 0) {
                    parsed_floats[floats_idx] = std::stof(char_buff, &buff_idx);
                    floats_idx++;
                    std::memset(char_buff, 0, sizeof(char_buff));
                    buff_idx = 0;
                }
                break;

            default:
                char_buff[buff_idx] = c;
                buff_idx++;
                break;
        };
    };

    return reduce_array(shape_holder, shape_idx);
}

int main()
{
    std::cout << "Hello from C++" << std::endl;

    string my_vector = "[[[1.2, 2.3], [3.2, 3.4], [3.2, 3.4]] \\
                            , [[3.2, 3.4], [3.2, 3.4], [3.2, 3.4]]]";

    sized_array<int> shape = parse_shape(my_vector);

    for (int i = 0; i < shape.length; i++) {
        std::cout << shape.data[i] << std::endl;
    }

    return 0;
}
