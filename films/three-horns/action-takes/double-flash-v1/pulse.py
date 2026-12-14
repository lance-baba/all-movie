"""Drive a light's normalized emissive power. Times in seconds, no camera dependency."""
def power(t, starts=(3.01,4.10), rise=.078, hold_to=.36, end=.48):
    if not (0 < rise <= hold_to < end):
        raise ValueError('bad envelope')
    def ramp(u):
        u=min(1.,max(0.,u))
        return u*u*(3-2*u)
    return max(ramp((t-a)/rise)*ramp((a+end-t)/(end-hold_to)) for a in starts)

if __name__=='__main__':
    for i in range(72):
        print(i, power((i+60)/24))
