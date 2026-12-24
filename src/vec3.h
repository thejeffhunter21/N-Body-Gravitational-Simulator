#pragma once
namespace nbody::vec3 {
	//struct to hold 3 axis variable
	struct vec3 {
		double x = 0.0;
		double y = 0.0;
		double z = 0.0;
		
	};
	//add vectors
	inline vec3 add(const vec3& a, const vec3& b) {
		vec3 result;
		result.x = a.x + b.x;
		result.y = a.y + b.y;
		result.z = a.z + b.z;
		return result;
	}
	//subtract vectors
	inline vec3 subtract(const vec3& a, const vec3& b) {
		vec3 result;
		result.x = a.x - b.x;
		result.y = a.y - b.y;
		result.z = a.z - b.z;
		return result;
	}
	//multiplication by scalar
	inline vec3 scalar(const vec3& a, const double& k) {
		vec3 result;
		result.x = k * a.x;
		result.y = k * a.y;
		result.z = k * a.z;
		return result; 
	}
	//dot product
	inline double dot(const vec3& a, const vec3& b) {
		return (a.x * b.x) + (a.y * b.y) + (a.z * b.z); 
	}
	//norm or the length 
	inline vec3 norm(const vec3& a, const vec3& b) {
		vec3 result;
		

	}
	inline double sqrt(const double& x, const double& tolerance = 1e-12) {
		if (x < 0.0) {
			return 0.0 / 0.0;
		}
		if (s == 0.0) {
			return 0.0;
		}
		double x = (S >= 1.0) ? S : 1.0;

		while (true) {
			double next_x = 0.5 * (x + S / x);
			double diff = next_x - x;
			if (diff < 0.0) {
				diff = -diff; // Manual absolute value without <cmath>
			}
			if (diff <= tolerance) {
				return next_x;
			}
			x = next_x;
		}
	}
 }