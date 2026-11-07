import hashlib, json, pathlib, re, zipfile, io
from concurrent.futures import ThreadPoolExecutor
import urllib.request
root=pathlib.Path(__file__).resolve().parents[1]
def download(url):
 with urllib.request.urlopen(url, timeout=180) as response:
  return response.read()
third=root/'third_party'; third.mkdir(exist_ok=True)
commit='4cf89a70942ca3252e46ace7e4552f53be9bef2e'
base='https://raw.githubusercontent.com/google-ai-edge/mediapipe/'+commit+'/'
queue=['mediapipe/util/tracking/motion_models.h','mediapipe/util/tracking/motion_models.cc','mediapipe/util/tracking/measure_time.h','mediapipe/util/tracking/measure_time.cc','mediapipe/framework/port/opencv_core_inc.h','mediapipe/framework/port/opencv_imgproc_inc.h','mediapipe/framework/port/opencv_calib3d_inc.h','LICENSE']
seen=set(); manifest={}
while queue:
 name=queue.pop()
 if name in seen: continue
 seen.add(name)
 dest=third/'mediapipe'/name
 content=dest.read_bytes() if dest.exists() else download(base+name)
 if not dest.exists():
  dest.parent.mkdir(parents=True,exist_ok=True); dest.write_bytes(content)
 manifest[name]=hashlib.sha256(content).hexdigest()
 text=content.decode('utf-8')
 for inc in re.findall(r'#include\s+"(mediapipe/[^"\n]+)"',text):
  if not inc.endswith('.pb.h'): queue.append(inc)
 print(name,flush=True)
(third/'mediapipe'/'UPSTREAM.json').write_text(json.dumps({'commit':commit,'sha256':manifest},indent=2))
def archive(spec):
 name,url,expected=spec; dest=third/name
 marker=dest/'DOWNLOAD.json'
 if marker.exists() and json.loads(marker.read_text())['sha256']==expected: return name+' already present'
 content=download(url)
 digest=hashlib.sha256(content).hexdigest()
 if digest!=expected: raise RuntimeError('SHA256 mismatch for '+name)
 with zipfile.ZipFile(io.BytesIO(content)) as z:
  prefix=z.namelist()[0].split('/')[0]+'/'
  for item in z.infolist():
   rel=item.filename.removeprefix(prefix)
   if not rel or item.is_dir(): continue
   out=dest/rel
   if not out.resolve().is_relative_to(dest.resolve()): raise RuntimeError('unsafe archive path')
   out.parent.mkdir(parents=True,exist_ok=True);out.write_bytes(z.read(item))
 marker.write_text(json.dumps({'url':url,'sha256':digest},indent=2))
 return name+' downloaded'
specs=[
 ('protobuf','https://github.com/protocolbuffers/protobuf/archive/refs/tags/v3.20.3.zip','04e1ed9664d1325b43723b6a62a4a41bf6b2b90ac72b5daee288365aad0ea47d'),
 ('abseil-cpp','https://github.com/abseil/abseil-cpp/archive/refs/tags/20240116.2.zip','69909dd729932cbbabb9eeaff56179e8d124515f5d3ac906663d573d700b4c7d'),
 ('eigen','https://gitlab.com/libeigen/eigen/-/archive/3.4.0/eigen-3.4.0.zip','eba3f3d414d2f8cba2919c78ec6daab08fc71ba2ba4ae502b7e5d4d99fc02cda')]
with ThreadPoolExecutor(max_workers=3) as pool:
 for result in pool.map(archive,specs):print(result,flush=True)
