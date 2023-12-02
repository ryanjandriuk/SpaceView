#pragma once
#include "VectorSpace.h"
#include "SpecialFunctions.h"
#include "NormedSpace.h"

namespace Winston {
	namespace Math {

		template <typename _VectorType, typename _FieldType>
		class InnerProductSpace
		{
		public:
			using VectorType = _VectorType;
			using FieldType = _FieldType;
			using VectorSpaceType = VectorSpace<VectorType, FieldType>;
			using InnerProductType = Function<FieldType(VectorType, VectorType)>;

			InnerProductSpace(VectorSpaceType _vectorSpace, InnerProductType _innerProduct)
				: m_vectorSpace(_vectorSpace)
				, m_innerProduct(_innerProduct) {}

			InnerProductSpace(const InnerProductSpace& other)
				: m_vectorSpace(other.m_vectorSpace)
				, m_innerProduct(other.m_innerProduct)
			{

			}
			
			
			inline FieldType Norm(VectorType vec)
			{
				return std::sqrt(m_innerProduct(vec, vec));
			}

			inline FieldType Metric(VectorType vec1, VectorType vec2)
			{
				return Norm(m_vectorSpace.Add(vec2, m_vectorSpace.AdditiveInverse(vec1)));
			}

			inline FieldType InnerProduct(VectorType vec1, VectorType vec2)
			{
				return m_innerProduct(vec1, vec2);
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
			InnerProductType m_innerProduct;
		};

	}
}