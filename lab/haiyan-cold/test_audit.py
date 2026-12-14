from unittest import TestCase,main
from audit import reasons,green,similarity,psnr
import numpy as np

def known():
    return [dict(frame=i,dB=41.2,mae=1.4,roiDB={'water':34.1},green=[0,0] if i<60 else [25,21],
                 deltaMAE=1.7) for i in range(72)]

class Check(TestCase):
    def test_identity(self):
        y=np.arange(1600*800,dtype=np.float32).reshape(800,1600)%215
        self.assertAlmostEqual(similarity(y,y),1,places=7)
        self.assertLess(similarity(y,y+30),1)
        self.assertAlmostEqual(psnr(y-y+1),48.1308,places=3)
        self.assertEqual(reasons(known()),[])
    def test_part(self):
        r=known()
        r[22]['roiDB']['water']=30
        self.assertEqual(reasons(r),[['detail',1,22]])
    def test_light(self):
        im=np.zeros((800,1600,3),np.float32)
        im[398:400,430:433,1]=220
        self.assertEqual(green(im),[6,0])
        for f in (59,60,71):
            r=known()
            r[f]['green']=[0,22] if f>=60 else [25,0]
            self.assertEqual(reasons(r),[['green',None,60]])
    def test_flicker(self):
        r=known()
        r[7].update(dB=38,mae=1.51,deltaMAE=2.01)
        self.assertEqual(reasons(r),[['PSNR',1,7],['MAE',1,7],['temporal',1,7]])
if __name__=='__main__':main()
