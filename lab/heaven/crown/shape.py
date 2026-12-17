from pathlib import Path
import sys
sys.path.insert(0,str(Path(__file__).resolve().parents[1]))
import forms
OBJECTS=list(forms.OBJECTS)
forms.OBJECTS=OBJECTS
OBJECTS.extend([('crossing','bridge(0,0,-80,80,true)',-14,129),
                ('citadel','palace({},1,4,true)',24,81),
                ('gatehouse','palace({},.58,2,true)',8,52)])
if __name__=='__main__':forms.inspect(Path(sys.argv[1]))
