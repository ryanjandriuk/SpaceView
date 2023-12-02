#ifndef COMMON_MATH_H_
#define COMMON_MATH_H_

#include "SpecialFunctions.h"
#include "Field.h"
#include "VectorSpace.h"
#include "InnerProductSpace.h"
#include "Vector.h"
#include <algorithm>

namespace Winston {
	namespace Math {
		typedef InnerProduct<float, float> RealInnerProduct1D;
		typedef InnerProduct<Vector2, float> RealInnerProduct2D;
		typedef InnerProduct<Vector3, float> RealInnerProduct3D;

		extern RealInnerProduct1D EuclideanInnerProduct1D;
		extern RealInnerProduct2D EuclideanInnerProduct2D;
		extern RealInnerProduct3D EuclideanInnerProduct3D;

		typedef Norm<float, float> RealNorm1D;
		typedef Norm<Vector2, float> RealNorm2D;
		typedef Norm<Vector3, float> RealNorm3D;

		extern RealNorm1D EuclideanNorm1D;
		extern RealNorm2D EuclideanNorm2D;
		extern RealNorm3D EuclideanNorm3D;

		extern RealNorm3D ChebyshevNorm3D;

		extern RealNorm3D TaxicabNorm3D;

		extern RealNorm3D LOneHalfNorm3D;

		typedef Metric<float, float> RealMetric1D;
		typedef Metric<Vector2, float> RealMetric2D;
		typedef Metric<Vector3, float> RealMetric3D;

		extern RealMetric1D EuclideanMetric1D;
		extern RealMetric2D EuclideanMetric2D;
		extern RealMetric3D EuclideanMetric3D;

		extern RealMetric3D ChebyshevMetric3D;

		extern RealMetric3D TaxicabMetric3D;

		extern RealMetric3D LOneHalfMetric3D;

		typedef BinaryOperation<float> RealBinaryOperation1D;
		typedef BinaryOperation<Vector2> RealBinaryOperation2D;
		typedef BinaryOperation<Vector3> RealBinaryOperation3D;

		extern RealBinaryOperation1D Addition1D;
		extern RealBinaryOperation2D Addition2D;
		extern RealBinaryOperation3D Addition3D;

		extern RealBinaryOperation1D Multiplication1D;

		typedef UnaryOperation<float> RealUnaryOperation1D;

		extern RealUnaryOperation1D Negative1D;

		typedef Field<float> RealField;

		extern RealField R;

		extern BinaryOperation<Vector2, float, Vector2> RxR2Product;

		extern VectorSpace<Vector2, float> R2;
		extern VectorSpace<Vector3, float> R3;

		extern InnerProductSpace<Vector2, float> EuclideanR2;
		extern InnerProductSpace<Vector3, float> EuclideanR3;

		extern NormedSpace<Vector2, float> EuclideanNormR2;
		extern NormedSpace<Vector3, float> EuclideanNormR3;
		extern NormedSpace<Vector3, float> ChebyshevNormR3;
		extern NormedSpace<Vector3, float> TaxicabNormR3;
		extern NormedSpace<Vector3, float> LOneHalfNormR3;

		extern MetricSpace<Vector2, float> EuclideanMetricR2;
		extern MetricSpace<Vector3, float> EuclideanMetricR3;

		extern MetricSpace<Vector3, float> ChebyshevMetricR3;
		extern MetricSpace<Vector3, float> TaxicabMetricR3;
		extern MetricSpace<Vector3, float> LOneHalfMetricR3;
	}
}
#endif