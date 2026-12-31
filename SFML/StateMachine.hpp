#pragma once

#include <memory>
#include <stack>

#include "State.hpp"

namespace NDR
{
	typedef std::unique_ptr<State> StateRef;

	class StateMachine
	{
	public:
		StateMachine() {}
		~StateMachine() {}

		void AddState(StateRef newState, bool isReplacing = true);
		void RemoveState();

		void ProcessStateChanges();

		bool HasActiveState() const { return !_states.empty(); }
		StateRef& GetActiveState();

	private:
		std::stack<StateRef> _states;
		StateRef _newState;

		bool _isRemoving = false;
		bool _isAdding = false;
		bool _isReplacing = true;

	};
}