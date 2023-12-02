#pragma once
#include "Operations.h"

namespace Winston {
	namespace Math {

		template <typename _VectorType, typename _FieldType>
		using InnerProduct = BinaryOperation<_FieldType, _VectorType, _VectorType>;

		template <typename _VectorType, typename _FieldType>
		using Norm = UnaryOperation<_FieldType, _VectorType>;

		template <typename _VectorType, typename _FieldType>
		using Metric = BinaryOperation<_FieldType, _VectorType, _VectorType>;
	}
}