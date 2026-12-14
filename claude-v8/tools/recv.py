import http.server,sys,os,time
D=sys.argv[1]
class H(http.server.BaseHTTPRequestHandler):
    def do_OPTIONS(s):
        s.send_response(204);s.send_header('Access-Control-Allow-Origin','*');s.send_header('Access-Control-Allow-Headers','*');s.send_header('Access-Control-Allow-Private-Network','true');s.end_headers()
    def do_POST(s):
        n=int(s.headers['Content-Length']);b=s.rfile.read(n);name=os.path.basename(s.path.strip('/')) or 'f%d.txt'%time.time()
        open(os.path.join(D,name),'wb').write(b);s.send_response(200);s.send_header('Access-Control-Allow-Origin','*');s.end_headers();s.wfile.write(b'ok')
http.server.HTTPServer(('127.0.0.1',8765),H).serve_forever()
