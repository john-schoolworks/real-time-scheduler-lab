#include <algorithm>
#include <cassert>
#include <climits>
#include <iostream>
#include <numeric>
#include <string>
#include <vector>
struct Task {std::string name; int period, execution, deadline;};
enum class AnalysisStatus {Schedulable, Unschedulable, Inconclusive, Error};
enum class VerificationStatus {Verified, Failed, Inconclusive, Error};
struct WCRTResult {int responseTime, slack; bool converged; AnalysisStatus status;};
int safeMultiply(int a,int b){if(a<0||b<0||(a>0&&b>INT_MAX/a))return -1;return a*b;}
int safeAdd(int a,int b){if(a<0||b<0||b>INT_MAX-a)return -1;return a+b;}
int ceilDiv(int a,int b){return a<0||b<=0?-1:a/b+(a%b!=0);}
WCRTResult calculateWCRT(int C,int D,const std::vector<Task>& hp,int limit=10){
 auto error=[](){return WCRTResult{-1,0,false,AnalysisStatus::Error};};
 if(C<0||D<=0)return error();
 for(const auto& t:hp)if(t.period<=0||t.execution<0)return error();
 int R=C;
 if(R>D)return {R,D-R,false,AnalysisStatus::Unschedulable};
 for(int i=0;i<limit;++i){int next=C;for(const auto& t:hp){next=safeAdd(next,safeMultiply(ceilDiv(R,t.period),t.execution));if(next<0)return error();}
 if(next>D)return {next,D-next,false,AnalysisStatus::Unschedulable};
 if(next==R)return {R,D-R,true,AnalysisStatus::Schedulable};
 R=next;}
 return {R,D-R,false,AnalysisStatus::Inconclusive};}
struct TaskState {int remaining=0; long long nextRelease=0,absoluteDeadline=0; bool active=false;};
struct SimulationResult {std::vector<std::string> timeline;bool deadlineMiss=false;int endTime=0;};
SimulationResult simulateScheduler(const std::vector<Task>& tasks,int duration){std::vector<TaskState> states(tasks.size());SimulationResult r;
 auto missed=[&](int now){for(const auto& s:states)if(s.active&&s.remaining>0&&now>=s.absoluteDeadline)return true;return false;};
 for(int now=0;now<duration;++now){if(missed(now)){r.deadlineMiss=true;return r;}for(std::size_t i=0;i<tasks.size();++i){auto& s=states[i];const auto& t=tasks[i];if(now==s.nextRelease)s={t.execution,static_cast<long long>(now)+t.period,static_cast<long long>(now)+t.deadline,t.execution>0};}
 std::size_t i=0;while(i<states.size()&&!states[i].active)++i;if(i==states.size())r.timeline.push_back("Idle");else{r.timeline.push_back(tasks[i].name);if(--states[i].remaining==0)states[i].active=false;}r.endTime=now+1;}
 r.deadlineMiss=missed(r.endTime);return r;}
struct VerificationReport {int hyperperiod;double utilization;bool analysisPassed,simulationRan,deadlineMiss,verified;VerificationStatus status;};
VerificationReport initializeReport(){return {0,0.0,false,false,false,false,VerificationStatus::Inconclusive};}
VerificationStatus determineVerificationStatus(AnalysisStatus a,bool complete,bool miss){if(a==AnalysisStatus::Error)return VerificationStatus::Error;if(a==AnalysisStatus::Unschedulable||miss)return VerificationStatus::Failed;if(a==AnalysisStatus::Inconclusive||!complete)return VerificationStatus::Inconclusive;return VerificationStatus::Verified;}
VerificationReport generateReport(std::vector<Task> tasks,int cap=100000){auto r=initializeReport();if(cap<=0){r.status=VerificationStatus::Error;return r;}for(const auto& t:tasks)if(t.period<=0||t.deadline<=0||t.deadline>t.period||t.execution<0){r.status=VerificationStatus::Error;return r;}
 std::stable_sort(tasks.begin(),tasks.end(),[](const Task& a,const Task& b){return a.period<b.period;});
 int H=1;AnalysisStatus a=AnalysisStatus::Schedulable;std::vector<Task> hp;
 for(const auto& t:tasks){r.utilization+=static_cast<double>(t.execution)/t.period;if(H>0)H=safeMultiply(H/std::gcd(H,t.period),t.period);auto w=calculateWCRT(t.execution,t.deadline,hp);hp.push_back(t);if(w.status==AnalysisStatus::Error|| (a!=AnalysisStatus::Error&&w.status==AnalysisStatus::Unschedulable)|| (a==AnalysisStatus::Schedulable&&w.status==AnalysisStatus::Inconclusive))a=w.status;}
 r.hyperperiod=H;r.analysisPassed=a==AnalysisStatus::Schedulable;bool complete=false;if(H>0&&H<=cap&&a!=AnalysisStatus::Error){auto s=simulateScheduler(tasks,H);r.simulationRan=true;r.deadlineMiss=s.deadlineMiss;complete=s.endTime==H&&s.timeline.size()==static_cast<std::size_t>(H);}
 r.status=determineVerificationStatus(a,complete,r.deadlineMiss);r.verified=r.status==VerificationStatus::Verified;return r;}
int main(){int passed=0;auto check=[&](bool b){assert(b);++passed;};std::vector<Task> tasks={{"Attitude",10,1,10},{"Sensor",20,2,20},{"Health",100,5,100},{"Command",200,10,200},{"Telemetry",1000,20,1000}};std::vector<Task> hp;std::vector<int> expected={1,3,8,19,46};for(std::size_t i=0;i<tasks.size();++i){auto w=calculateWCRT(tasks[i].execution,tasks[i].deadline,hp);check(w.responseTime==expected[i]&&w.converged);std::cout<<tasks[i].name<<": R="<<w.responseTime<<" slack="<<w.slack<<'\n';hp.push_back(tasks[i]);}auto r=generateReport(tasks);check(r.verified&&r.hyperperiod==1000);check(r.utilization>0.31999&&r.utilization<0.32001);check(generateReport(tasks,999).status==VerificationStatus::Inconclusive);check(generateReport({{"bad",0,1,1}}).status==VerificationStatus::Error);check(generateReport({{"A",5,4,5},{"B",10,4,10}}).status==VerificationStatus::Failed);check(generateReport({{"A",5,5,5}}).verified);check(generateReport({}).verified);check(generateReport({{"A",5,0,5}}).verified);check(calculateWCRT(20,40,{{"A",10,1,10},{"B",20,2,20},{"C",100,5,100}},2).status==AnalysisStatus::Inconclusive);check(calculateWCRT(INT_MAX,INT_MAX,{{"A",1,2,1}}).status==AnalysisStatus::Error);check(calculateWCRT(20,15,{{"bad",0,1,1}}).status==AnalysisStatus::Error);auto s=simulateScheduler({{"A",5,2,5},{"B",10,4,10}},10);check(s.timeline==std::vector<std::string>({"A","A","B","B","B","A","A","B","Idle","Idle"}));check(simulateScheduler({{"A",5,4,5},{"B",10,4,10}},10).deadlineMiss);check(generateReport({{"A",46337,0,46337},{"B",46349,0,46349}}).status==VerificationStatus::Inconclusive);std::cout<<"U="<<r.utilization*100<<"% H="<<r.hyperperiod<<" ms Verified="<<r.verified<<"\n"<<passed<<" checks passed\n";}
