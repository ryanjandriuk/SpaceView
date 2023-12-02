#include "CommonMath.h"
#include "Vector.h"

//namespace Math {
//	RealNorm1D EuclideanNorm1D([](double x) { return fabs(x); });
//	RealNorm3D EuclideanNorm3D([](Vector3 x) { return std::sqrt(x.x * x.x + x.y * x.y + x.z * x.z); });
//	RealNorm1D ChebyshevNorm1D([](double x) { return fabs(x); });
//	RealNorm3D ChebyshevNorm3D([](Vector3 x) { return std::max({ fabs(x.x), fabs(x.y), fabs(x.z) }); });
//	RealNorm1D TaxicabNorm1D([](double x) {return fabs(x); });
//	RealNorm3D TaxicabNorm3D([](Vector3 x) { return fabs(x.x) + fabs(x.y) + fabs(x.z); });
//
//	RealMetric1D EuclideanMetric1D([](double x, double y) { return fabs(x - y); });
//	RealMetric3D EuclideanMetric3D([](Vector3 x, Vector3 y) { return std::sqrt(std::pow(x.x - y.x, 2) + std::pow(x.y - y.y, 2) + std::pow(x.z - y.z, 2)); });
//	RealMetric1D ChebyshevMetric1D([](double x, double y) { return fabs(x - y); });
//	RealMetric3D ChebyshevMetric3D([](Vector3 x, Vector3 y) { return std::max({ fabs(x.x - y.x), fabs(x.y - y.y), fabs(x.z - y.z) }); });
//	RealMetric1D TaxicabMetric1D([](double x, double y) {return fabs(x - y); });
//	RealMetric3D TaxicabMetric3D([](Vector3 x, Vector3 y) { return fabs(x.x - y.x) + fabs(x.y - y.y) + fabs(x.z - y.z); });
//}

namespace Winston {
	namespace Math {
		RealInnerProduct1D EuclideanInnerProduct1D([](float x, float y)		{return x * y; });
		RealInnerProduct2D EuclideanInnerProduct2D([](Vector2 a, Vector2 b) { return (a.x() * b.x()) + (a.y() * b.y()); });
		RealInnerProduct3D EuclideanInnerProduct3D([](Vector3 a, Vector3 b) { return (a.x() * b.x()) + (a.y() * b.y()) + (a.z() * b.z()); });

		RealNorm1D EuclideanNorm1D([](float x)	{return std::abs(x); });
		RealNorm2D EuclideanNorm2D([](Vector2 a) { return std::sqrt((a.x() * a.x()) + (a.y() * a.y())); });
		RealNorm3D EuclideanNorm3D([](Vector3 a) { return std::sqrt((a.x() * a.x()) + (a.y() * a.y()) + (a.z() * a.z())); });

		RealNorm3D ChebyshevNorm3D([](Vector3 a) { return std::max({ std::abs(a.x()), std::abs(a.y()), std::abs(a.z()) }); });

		RealNorm3D TaxicabNorm3D([](Vector3 a) { return std::abs(a.x()) + std::abs(a.y()) + std::abs(a.z()); });

		RealNorm3D LOneHalfNorm3D([](Vector3 a) { return (float)std::pow(
			std::pow(std::abs(a.x()), 0.5) + std::pow(std::abs(a.y()), 0.5) + std::pow(std::abs(a.z()), 0.5)
			, 2); });

		RealMetric1D EuclideanMetric1D([](float x, float y) {return std::abs(x - y); });
		RealMetric2D EuclideanMetric2D([](Vector2 a, Vector2 b) { return std::sqrt((a.x() - b.x()) * (a.x() - b.x()) + (a.y() - b.y()) * (a.y() - b.y())); });
		RealMetric3D EuclideanMetric3D([](Vector3 a, Vector3 b) { return std::sqrt(	(a.x() - b.x()) * (a.x() - b.x()) +
																					(a.y() - b.y()) * (a.y() - b.y()) +
																					(a.z() - b.z()) * (a.z() - b.z())); });

		RealMetric3D ChebyshevMetric3D([](Vector3 a, Vector3 b) { return std::max({ 
																				std::abs(a.x() - b.x()),
																				std::abs(a.y() - b.y()),
																				std::abs(a.z() - b.z()) }); });

		RealMetric3D TaxicabMetric3D([](Vector3 a, Vector3 b) { return std::abs(a.x() - b.x()) + std::abs(a.y() - b.y()) + std::abs(a.z() - b.z()); });

		RealMetric3D LOneHalfMetric3D([](Vector3 a, Vector3 b) { return (float)std::pow(
			std::pow(std::abs(a.x() - b.x()), 0.5) + std::pow(std::abs(a.y() - b.y()), 0.5) + std::pow(std::abs(a.z() - b.z()), 0.5)
			, 2); });


		RealBinaryOperation1D Addition1D([](float a, float b) { return a + b; });
		RealBinaryOperation2D Addition2D([](Vector2 a, Vector2 b) { return a + b; });
		RealBinaryOperation3D Addition3D([](Vector3 a, Vector3 b) { return a + b; });

		RealBinaryOperation1D Multiplication1D([](float a, float b) { return a * b; });

		RealUnaryOperation1D EuclideanNegative1D([](float a) { return -a; });

		RealField R(Addition1D, Multiplication1D);


		BinaryOperation<Vector2, float, Vector2> RxR2Product([](float a, Vector2 b) { return Vector2({ a * b.x(), a * b.y() }); });
		VectorSpace<Vector2, float> R2(R, RxR2Product, Addition2D, [](Vector2 v) {return Vector2({-v.x(), -v.y()});
	});

		BinaryOperation<Vector3, float, Vector3> RxR3Product([](float a, Vector3 b) { return Vector3({ a * b.x(), a * b.y(), a * b.z() }); });
		VectorSpace<Vector3, float> R3(R, RxR3Product, Addition3D, [](Vector3 v) {return Vector3({ -v.x(), -v.y(), -v.z() }); });

		InnerProductSpace<Vector2, float> EuclideanR2(R2, EuclideanInnerProduct2D);
		InnerProductSpace<Vector3, float> EuclideanR3(R3, EuclideanInnerProduct3D);

		NormedSpace<Vector2, float> EuclideanNormR2(R2, EuclideanNorm2D);
		NormedSpace<Vector3, float> EuclideanNormR3(R3, EuclideanNorm3D);
		NormedSpace<Vector3, float> ChebyshevNormR3(R3, ChebyshevNorm3D);
		NormedSpace<Vector3, float> TaxicabNormR3(R3, TaxicabNorm3D);
		NormedSpace<Vector3, float> LOneHalfNormR3(R3, LOneHalfNorm3D);

		MetricSpace<Vector2, float> EuclideanMetricR2(R2, EuclideanMetric2D);
		MetricSpace<Vector3, float> EuclideanMetricR3(R3, EuclideanMetric3D);

		MetricSpace<Vector3, float> ChebyshevMetricR3(R3, ChebyshevMetric3D);
		MetricSpace<Vector3, float> TaxicabMetricR3(R3, TaxicabMetric3D);
		MetricSpace<Vector3, float> LOneHalfMetricR3(R3, LOneHalfMetric3D);
	}
}