#pragma once
#include "VectorSpace.h"
#include "SpecialFunctions.h"


namespace Winston {
	namespace Math {

		template <typename _VectorType, typename _FieldType>
		class MetricSpace
		{
		public:
			using VectorType = _VectorType;
			using FieldType = _FieldType;
			using VectorSpaceType = VectorSpace<VectorType, FieldType>;
			using MetricType = Function<FieldType(VectorType, VectorType)>;

			MetricSpace(VectorSpaceType _vectorSpace, MetricType _metric)
				: m_vectorSpace(_vectorSpace)
				, m_metric(_metric) {}

			MetricSpace(const MetricSpace& other)
				: m_vectorSpace(other.m_vectorSpace)
				, m_metric(other.m_metric) {}

			inline FieldType Metric(VectorType vec1, VectorType vec2)
			{
				return m_metric(vec1, vec2);
			}

			inline VectorType Multiply(VectorType vec1, VectorType vec2)
			{
				return m_vectorSpace.Multiply(vec1, vec2);
			}

			inline VectorType Multiply(FieldType a, VectorType vec)
			{
				return m_vectorSpace.Scale(a, vec);
			}

			inline VectorType Add(VectorType vec1, VectorType vec2)
			{
				return m_vectorSpace.Add(vec1, vec2);
			}

			inline VectorType Scale(FieldType a, VectorType vec)
			{
				return m_vectorSpace.Scale(a, vec);
			}

			inline VectorType Subtract(VectorType a, VectorType b)
			{
				return m_vectorSpace.Subtract(a, b);
			}

			inline VectorType AdditiveInverse(VectorType vec)
			{
				return m_vectorSpace.AdditiveInverse(vec);
			}

			inline VectorType Negate(VectorType vec)
			{
				return m_vectorSpace.AdditiveInverse(vec);
			}

			inline FieldType Negate(FieldType a)
			{
				return m_vectorSpace.Negate(a);
			}

			inline FieldType Reciprocal(FieldType a)
			{
				return m_vectorSpace.Reciprocal(a);
			}

			inline FieldType Add(FieldType a, FieldType b)
			{
				return m_vectorSpace.Add(a, b);
			}

			inline FieldType Multiply(FieldType a, FieldType b)
			{
				return m_vectorSpace.Multiply(a, b);
			}

			inline FieldType Subtract(FieldType a, FieldType b)
			{
				return m_vectorSpace.Subtract(a, b);
			}

			inline FieldType Divide(FieldType num, FieldType denom)
			{
				return m_vectorSpace.Divide(num, denom);
			}

			inline VectorType Divide(VectorType num, FieldType denom)
			{
				return Multiply(Reciprocal(denom), num);
			}

		private:
			VectorSpaceType m_vectorSpace;
			MetricType m_metric;
		};

	}
}