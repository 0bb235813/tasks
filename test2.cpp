#include <iostream>
#include <string_view>

class split_iterator
{
public:
    split_iterator() : finaly(true) {}
    split_iterator (std::string_view& s, char c) : str{s}, ch{c} {}

    split_iterator& operator++()
    {
        if (index == str.size()-1) {
            finaly = true;
            return *this;
        }
        helper();
        return *this;
    }

    char operator*()
    {
        if (space) return ' ';
        return str[index];
    }

    bool operator==(const split_iterator& other) const {
        return this->finaly == other.finaly;
    }

    bool operator!=(const split_iterator& other) const {
        return !(*this == other);
    }

private:
    void helper()
    {
        index+=2;
        if (index >= str.size()) {
            if (str[index-1] == ch) {
                --index;
                space = true;
            }
        }
        else if (str[index] == ch) {
            --index;
            space = true;
        }
        else space = false;
    }
    std::string_view str{};
    char ch{};
    bool space=false;
    unsigned index{};
    bool finaly = false;
};

int main()
{
    std::string_view str {"a,,b,"};
    char ch = ',';
    split_iterator g(str, ch);
    split_iterator end{};
    for (;g != end; ++g)
    {
        std::cout << *g << std::endl;
    }
}
