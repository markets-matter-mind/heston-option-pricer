#include <iostream>
#include "HestonTypes.hpp"

int main() {
	try {
	    // Instantiate option parameters
	    OptionSpec option{100.0, 100.0, 1.0, 0.05};
	    option.validate();

	    // Instantiate Heston model parameters
	    HestonParams heston{0.04, 2.0, 0.04, 0.3, -0.7};
	    heston.validate();

	    std::cout << "=========================================" << std::endl;
	    std::cout << "Project 1: Heston COS Engine Initialized!" << std::endl;
	    std::cout << "=========================================" << std::endl;
	    std::cout << "Asset Price (SO): " << option.S0 << std::endl;
	    std::cout << "Strike Price (K): " << option.K << std::endl;
	    std::cout << "Initial Vol (sqrt(v0)): " << std::sqrt(heston.vo) * 100.0 << "%" << std::endl;
	    std::cout << "Parameters validated successfully." << std::endl;
	} catch (const std::exception& e) {
		std::cerr << "Initialization Error: " << e.what() << std::endl;
		return 1;
	}

	return 0;
}
