#include "boyer_moore.hpp"

int main()
{
	static_assert(boyer_moore<3.14159, 3.14159, 3.14159, 'x', 'x'> == 3.14159, "x");
	static_assert(boyer_moore<1, 2, 3, 1, 1, 'x', 3.14159, 1> == 1, "x");
	static_assert(boyer_moore<1, 2, false, 1, 1, 'x', 3.14159, 1> == 1, "x");
}