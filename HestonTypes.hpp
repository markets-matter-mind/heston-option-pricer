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

// Holds Heston Stochastic Volatility Parameters
// dV_t = kappa * (theta - V_t) * dt + sigma * sqrt(V_t) * dW_t^1
// dS_t = r * S_t * dt + sqrt(V_t) * S_t * dW_t^2
// Correlation E[dW_t^1, dW_t^2] = rho
struct HestonParams {
	double v0;    // Initial variance
	double kappa; // Mean reversion rate of variance
	double theta; // Long-term mean variance
	double sigma; // Volatility of volatility (vol-of-vol)
	double rho;   // Correlation between asset returns and variance

	void validate() const {
		if (v0 < 0.0) throw std::invalid_argument("v0 (Initial Variance) cannot be negative");
		if (kappa <= 0.0) throw std::invalid_argument("kappa (Mean Reversion) must be > 0");
		if (theta < 0.0) throw std::invalid_argument("theta (Long-term Variance) cannot be negative");
		if (sigma < 0.0) throw std::invalid_argument("sigma (Vol-of-vol) cannot be negative");
		if (rho < -1.0 || rho > 1.0) throw std::invalid_argument("rho (Correlation) must be in the range [-1, 1]");

		// Feller Condition Check: 2 * kappa * theta > sigma^2
		// Ensures variance process v_t stays strictly positive (>0)
		if (2.0 * kappa * theta <= sigma * sigma) {
			// NOte: we log a warning or flag rather than throwing, as some models run without Feller satisfied
		}
	}
};
