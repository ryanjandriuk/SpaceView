#pragma once
#include "Field.h"

namespace Winston {
	namespace Math {


		template <typename _VectorType, typename _FieldScalarType>
		class VectorSpace
		{
		public:
			using VectorType = _VectorType;
			using FieldScalarType = _FieldScalarType;
			using FieldType = Field<FieldScalarType>;
			using ScalarVectorMultiplicationType = Function<VectorType(FieldScalarType, VectorType)>;
			using VectorAdditionType = Function<VectorType(VectorType, VectorType)>;
			using UnaryVectorOpType = Function<VectorType(VectorType)>;

			VectorSpace(FieldType _field,
						ScalarVectorMultiplicationType _scalarVectorMultiplication,
						VectorAdditionType _vectorAddition)
				: m_field(_field) 
				, m_scalarVectorMultiplication(_scalarVectorMultiplication) 
				, m_vectorAddition(_vectorAddition) 
				, m_vectorAdditiveInverse([](VectorType v) { return -v; })
			{}

			VectorSpace(FieldType _field,
				ScalarVectorMultiplicationType _scalarVectorMultiplication,
				VectorAdditionType _vectorAddition,
				UnaryVectorOpType _vectorAdditiveInverse)
				: m_field(_field)
				, m_scalarVectorMultiplication(_scalarVectorMultiplication)
				, m_vectorAddition(_vectorAddition)
				, m_vectorAdditiveInverse(_vectorAdditiveInverse)
			{}

			inline VectorType Scale(FieldScalarType a, VectorType vec)
			{
				return m_scalarVectorMultiplication(a, vec);
			}

			inline VectorType Multiply(FieldScalarType a, VectorType vec)
			{
				return m_scalarVectorMultiplication(a, vec);
			}

			inline VectorType Add(VectorType a, VectorType b)
			{
				return m_vectorAddition(a, b);
			}

			inline VectorType Subtract(VectorType a, VectorType b)
			{
				return m_vectorAddition(a, m_vectorAdditiveInverse(b));
			}

			inline VectorType AdditiveInverse(VectorType vec)
			{
				return m_vectorAdditiveInverse(vec);
			}

			inline VectorType Negate(VectorType vec)
			{
				return m_vectorAdditiveInverse(vec);
			}

			inline FieldScalarType Negate(FieldScalarType a)
			{
				return m_field.Negate(a);
			}

			inline FieldScalarType Reciprocal(FieldScalarType a)
			{
				return m_field.Reciprocal(a);
			}

			inline FieldScalarType Add(FieldScalarType a, FieldScalarType b)
			{
				return m_field.Add(a, b);
			}

			inline FieldScalarType Multiply(FieldScalarType a, FieldScalarType b)
			{
				return m_field.Multiply(a, b);
			}

			inline FieldScalarType Subtract(FieldScalarType a, FieldScalarType b)
			{
				return m_field.Subtract(a, b);
			}

			inline FieldScalarType Divide(FieldScalarType num, FieldScalarType denom)
			{
				return m_field.Divide(num, denom);
			}

		private:
			FieldType m_field;
			ScalarVectorMultiplicationType m_scalarVectorMultiplication;
			VectorAdditionType m_vectorAddition;
			UnaryVectorOpType m_vectorAdditiveInverse;
		};

			
	}
}