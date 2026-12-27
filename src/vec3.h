#pragma once
#include <limits>
namespace nbody {
	//struct to hold 3 axis variable
	struct Vec3 {
		double x = 0.0;
		double y = 0.0;
		double z = 0.0;
		
	};
	namespace Vec3_op{
		//add vectors
		inline Vec3 add(const Vec3& a, const Vec3& b) {
			Vec3 result;
			result.x = a.x + b.x;
			result.y = a.y + b.y;
			result.z = a.z + b.z;
			return result;
		}
		//subtract vectors
		inline Vec3 subtract(const Vec3& a, const Vec3& b) {
			Vec3 result;
			result.x = a.x - b.x;
			result.y = a.y - b.y;
			result.z = a.z - b.z;
			return result;
		}
		//multiplication by scalar
		inline Vec3 scalar(const Vec3& a, const double& k) {
			Vec3 result;
			result.x = k * a.x;
			result.y = k * a.y;
			result.z = k * a.z;
			return result; 
		}
		//dot product
		inline double dot(const Vec3& a, const Vec3& b) {
			return (a.x * b.x) + (a.y * b.y) + (a.z * b.z); 
		}

		// Newton's method square root (no <cmath>)
		//this is jsut an exercise to practice coding. actual simulation will use cmath sqrt
		inline double newtons_sqrt(const double& S) {
			if (S < 0.0 || S != S) {           // negative or NaN input
				return std::numeric_limits<double>::quiet_NaN();
			}
			if (S == 0.0 || S == std::numeric_limits<double>::infinity()) {
				return S;
			}
			// Start at or above the true root: max(S, 1) >= sqrt(S)
			double x = (S >= 1.0) ? S : 1.0;

			// Starting above the root, Newton's iterates decrease monotonically.
			// Stop as soon as they stop decreasing -> always terminates, full precision.
			while (true) {
				double next_x = 0.5 * (x + S / x);
				if (next_x >= x) {
					return x;
				}
				x = next_x;
			}
		}
			//magnitude (length) of a single vector
		inline double magnitude(const Vec3& a) {
			return newtons_sqrt(dot(a, a));
		}
	}
 }