#pragma once

#include <memory>
#include <stack>
#include "State.hpp"

using namespace std;
typedef unique_ptr<State> StateRef;

class StateMachine
{
private:
	stack<StateRef> states;
	StateRef newState;
	bool bIsRemoving;
	bool bIsAdding;
	bool bIsReplacing;

public:
	StateRef& GetActiveState();

public:
	StateMachine();
	~StateMachine() {}

	void AddState(StateRef _state, bool _isReplacing = true);
	void RemoveState();
	void ProcessStateChanges();

};