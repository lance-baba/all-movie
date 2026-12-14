// Independent diagnostic pass. Object tagging does not alter the production integrator.
vector<unsigned char> groupId;
struct Tag{
 size_t start;
 int id;
 Tag(int i):start(sets[0].tri.size()),id(i){}
 ~Tag(){
  groupId.resize(sets[0].tri.size());
  fill(groupId.begin()+start,groupId.end(),id);
 }
};
