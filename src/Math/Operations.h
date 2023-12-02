#pragma once
#include <functional>

namespace Winston {
	namespace Math {

		template <typename Sig>
		using Function = std::function<Sig>;

		template <typename T, typename... Ts>
		class BinaryOperation;

		template <typename Out, typename In1, typename In2>
		class BinaryOperation<Out, In1, In2>
		{
		public:
			using OutType = Out;
			using LHSType = In1;
			using RHSType = In2;

			BinaryOperation(Function<OutType(LHSType, RHSType)> _func)
				: m_func(_func) {}

			inline OutType operator()(LHSType lhs, RHSType rhs)
			{
				return m_func(lhs, rhs);
			}

			operator Function<OutType(LHSType, RHSType)>()
			{
				return m_func;
			}

		private:
			const Function<OutType(LHSType, RHSType)> m_func;
		};

		template <typename X>
		class BinaryOperation<X>
		{
		public:
			using OutType = X;
			using LHSType = X;
			using RHSType = X;

			BinaryOperation(Function<X(X, X)> _func)
				: m_func(_func) {}

			inline X operator()(X lhs, X rhs)
			{
				return m_func(lhs, rhs);
			}

			operator Function<OutType(LHSType, RHSType)>()
			{
				return m_func;
			}

		private:
			const Function<X(X, X)> m_func;
		};

		template <typename... Ts>
		class UnaryOperation;

		template <typename _Type>
		class UnaryOperation<_Type>
		{
		public:
			using Type = _Type;
			using OutType = Type;
			using InType = Type;

			UnaryOperation(Function<OutType(InType)> _func)
				: m_func(_func) {}

			inline OutType operator()(InType val)
			{
				return m_func(val);
			}

			operator Function<OutType(InType)>()
			{
				return m_func;
			}
			
		private:
			const Function<OutType(InType)> m_func;
		};

		template <typename _OutType, typename _InType>
		class UnaryOperation<_OutType, _InType>
		{
		public:
			using OutType = _OutType;
			using InType = _InType;

			UnaryOperation(Function<OutType(InType)> _func)
				: m_func(_func) {}

			inline OutType operator()(InType val)
			{
				return m_func(val);
			}

			operator Function<OutType(InType)>()
			{
				return m_func;
			}

		private:
			const Function<OutType(InType)> m_func;
		};
	}
}