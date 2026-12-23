# two pretend pools for net_test.c: yours (43331) can be switched off, and turns down every third share. The backup (43332) takes them all
import socket,threading,json,time
def up(): 
    try: return open('/tmp/mockpool.ctl').read().strip()!='down'
    except OSError: return True
def serve(c,mine):
    n=0;c.settimeout(.1);b=b''
    def tx(o): c.sendall((json.dumps(o)+'\n').encode())
    try:
        while not mine or up():
            try: d=c.recv(4096)
            except socket.timeout: continue
            if not d: break
            b+=d
            while b'\n' in b:
                l,b=b.split(b'\n',1);m=json.loads(l);k=m['method']
                if k=='mining.subscribe': tx({"id":m['id'],"result":[[["mining.notify","x"]],"abcd1234",4],"error":None})
                elif k=='mining.authorize':
                    tx({"id":m['id'],"result":True,"error":None});tx({"id":None,"method":"mining.set_difficulty","params":[0.001]})
                    tx({"id":None,"method":"mining.notify","params":["j1","00"*32,"01000000"+"00"*20,"ff"*20,[],"20000000","17021369","65000000",True]})
                elif k=='mining.submit':
                    n+=1
                    if mine and n%3==0: tx({"id":m['id'],"result":None,"error":[21,"Job not found",""]} if n%2 else {"id":m['id'],"result":False,"error":None})
                    else: tx({"id":m['id'],"result":True,"error":None})
    except OSError: pass
    c.close()
def listen(port,mine):
    s=None
    while True:
        if mine and not up():
            if s: s.close();s=None
            time.sleep(.05);continue
        if not s:
            s=socket.socket();s.setsockopt(socket.SOL_SOCKET,socket.SO_REUSEADDR,1);s.bind(('127.0.0.1',port));s.listen(5);s.settimeout(.1)
        try: c,_=s.accept()
        except socket.timeout: continue
        threading.Thread(target=serve,args=(c,mine),daemon=True).start()
threading.Thread(target=listen,args=(43331,True),daemon=True).start();listen(43332,False)
