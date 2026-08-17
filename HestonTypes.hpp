#pragma once

#include <stdexcept>
#include <cmath>

// Enum class for type-safe option classification
enum class OptionType {
	Call,
	Put
};

// Holds option contract specifications
struct OptionSpec {
	double S0; // Current Asset Price
	double K;  // Strike Price
	double T;  // Expiration Time (in years)
	double r;  // Risk-free Interest Rate
	
	void validate() const {
		if (S0 <= 0.0) throw std::invalid_argument("S0 (Asset Price) must be > 0");
		if (K <= 0.0) throw std::invalid_argument("K (Strike) must be > 0");
		if (T <= 0.0) throw std::invalid_argument("T (Maturity) must be > 0");
		if (r < 0.0) throw std::invalid_argument("r (Interest Rate) cannot be negative");
	}
};


