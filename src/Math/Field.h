#pragma once
#include "Operations.h"

namespace Winston {
	namespace Math {

		template <typename _ScalarType>
		class Field
		{
		public:
			using ScalarType = _ScalarType;
			using BinaryOpType = Function<ScalarType(ScalarType, ScalarType)>;
			using UnaryOpType = Function<ScalarType(ScalarType)>;

			Field(BinaryOpType _addition, BinaryOpType _multiplication)
				: m_addition(_addition)
				, m_multiplication(_multiplication)
				, m_additiveInverse([](ScalarType a) {return -a; })
				, m_multiplicativeInverse([](ScalarType a) {return 1 / a; })
			{}

			Field(BinaryOpType _addition, BinaryOpType _multiplication, UnaryOpType _additiveInverse, UnaryOpType _multiplicativeInverse)
				: m_addition(_addition)
				, m_multiplication(_multiplication)
				, m_additiveInverse(_additiveInverse)
				, m_multiplicativeInverse(_multiplicativeInverse)
			{}

			inline const BinaryOpType Addition()
			{
				return m_addition;
			}

			inline const BinaryOpType Multiplication()
			{
				return m_multiplication;
			}

			inline ScalarType Negate(ScalarType a)
			{
				return m_additiveInverse(a);
			}

			inline ScalarType Reciprocal(ScalarType a)
			{
				return m_multiplicativeInverse(a);
			}

			inline ScalarType Add(ScalarType a, ScalarType b)
			{
				return m_addition(a, b);
			}

			inline ScalarType Multiply(ScalarType a, ScalarType b)
			{
				return m_multiplication(a, b);
			}

			inline ScalarType Subtract(ScalarType a, ScalarType b)
			{
				return m_addition(a, m_additiveInverse(b));
			}

			inline ScalarType Divide(ScalarType num, ScalarType denom)
			{
				return m_multiplication(num, m_multiplicativeInverse(denom));
			}

		private:
			const BinaryOpType m_addition;
			const BinaryOpType m_multiplication;
			const UnaryOpType m_additiveInverse;
			const UnaryOpType m_multiplicativeInverse;
		};
		

	}
}