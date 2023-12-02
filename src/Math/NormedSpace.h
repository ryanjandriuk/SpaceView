#pragma once
#include "VectorSpace.h"
#include "SpecialFunctions.h"
#include "MetricSpace.h"


namespace Winston {
	namespace Math {

		template <typename _VectorType, typename _FieldType>
		class NormedSpace
		{
		public:
			using VectorType = _VectorType;
			using FieldType = _FieldType;
			using VectorSpaceType = VectorSpace<VectorType, FieldType>;
			using NormType = Function<FieldType(VectorType)>;

			NormedSpace(VectorSpaceType _vectorSpace, NormType _norm)
				: m_vectorSpace(_vectorSpace)
				, m_norm(_norm) {}

			NormedSpace(const NormedSpace& other)
				: m_vectorSpace(other.m_vectorSpace)
				, m_norm(other.m_norm) {}

			inline FieldType Norm(VectorType vec)
			{
				return m_norm(vec);
			}

			inline FieldType Metric(VectorType vec1, VectorType vec2)
			{
				return Norm(m_vectorSpace.Add(vec2, m_vectorSpace.AdditiveInverse(vec1)));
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

			inline VectorType Normalize(VectorType vec)
			{
				return Divide(vec, Norm(vec));
			}

		private:
			VectorSpaceType m_vectorSpace;
			NormType m_norm;
		};

	}
}