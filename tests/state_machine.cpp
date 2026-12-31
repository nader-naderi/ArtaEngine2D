#include "StateMachine.hpp"
#include <iostream>
#include <stdexcept>
#include <vector>
#include <string>
using namespace NDR;
static void check(bool ok, const char* name){if(!ok) throw std::runtime_error(name); std::cout<<"PASS "<<name<<"\n";}
struct Mock : State {
 std::vector<std::string>& log; std::string name;
 Mock(std::vector<std::string>& l, std::string n):log(l),name(n){}
 ~Mock() override {log.push_back(name+":destroy");}
 void Init() override {log.push_back(name+":init");}
 void Pause() override {log.push_back(name+":pause");}
 void Resume() override {log.push_back(name+":resume");}
 void HandleInput() override{} void Update(float) override{} void Draw(float) override{}
};
int main(){
 std::vector<std::string> log; StateMachine sm;
 sm.ProcessStateChanges(); check(!sm.HasActiveState(),"initial empty");
 sm.RemoveState(); sm.ProcessStateChanges();
 sm.AddState(StateRef(new Mock(log,"A"))); sm.ProcessStateChanges();
 check(sm.HasActiveState() && log == std::vector<std::string>{"A:init"},"empty removal consumed");
 sm.ProcessStateChanges(); check(sm.HasActiveState(),"no stale removal");
 sm.AddState(StateRef(new Mock(log,"B")),false); sm.ProcessStateChanges();
 check(log[1]=="A:pause" && log[2]=="B:init","push pauses");
 sm.RemoveState(); sm.ProcessStateChanges();
 check(log[3]=="B:destroy" && log[4]=="A:resume","pop destroys and resumes");
 sm.AddState(StateRef(new Mock(log,"C"))); sm.ProcessStateChanges();
 check(log[5]=="A:destroy" && log[6]=="C:init","replace");
 sm.RemoveState(); sm.ProcessStateChanges(); check(!sm.HasActiveState(),"last pop");
 bool threw=false;try{sm.GetActiveState();}catch(const std::logic_error&){threw=true;}check(threw,"empty access reports error");
 threw=false;try{sm.AddState(StateRef{});}catch(const std::invalid_argument&){threw=true;}check(threw,"null rejected");
}
