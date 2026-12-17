"""Admin bootstrap. Agents must never possess either publisher's credentials."""
import argparse, json, subprocess as sp
REPO='repos/lance-baba/all-movie/'
def api(path,body=None):
    args=['gh','api',REPO+path]
    if body is not None:args+=['--method','POST','--input','-']
    return json.loads(sp.check_output(args,input=None if body is None else json.dumps(body).encode()))

def rule(branch,app):
    if branch not in ('main','gh-pages') or type(app)!=int or app<=0:
        raise ValueError('need dedicated installed GitHub App ID')
    return dict(name='V10 protected '+branch,target='branch',enforcement='active',
        bypass_actors=[dict(actor_id=app,actor_type='Integration',bypass_mode='always')],
        conditions=dict(ref_name=dict(include=['refs/heads/'+branch],exclude=[])),
        rules=[dict(type=k) for k in ('creation','update','non_fast_forward','deletion')])
def main():
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('branch',choices=['main','gh-pages'])
    p.add_argument('publisher_app_id',type=int)
    p.add_argument('--apply',action='store_true')
    a=p.parse_args()
    want=rule(a.branch,a.publisher_app_id)
    if not a.apply:
        print(json.dumps(want,indent=2))
        return
    # Never replace an existing ruleset, or grant the production agent a bypass.
    existing=[r for r in api('rulesets') if r['name']==want['name']]
    if len(existing)>1:raise SystemExit('HOLD duplicate rulesets')
    rid=(existing[0] if existing else api('rulesets',want))['id']
    live=api('rulesets/'+str(rid))
    if any(live.get(k)!=want[k] for k in ('name','target','enforcement','conditions','bypass_actors')):
        raise SystemExit('HOLD policy mismatch')
    if {x['type'] for x in live['rules']}!={x['type'] for x in want['rules']}:
        raise SystemExit('HOLD rule mismatch')
    if not any(x['type']=='update' and x['ruleset_id']==rid for x in api('rules/branches/'+a.branch)):
        raise SystemExit('HOLD rule not effective')
    print('Active',a.branch,rid)
if __name__=='__main__':main()
