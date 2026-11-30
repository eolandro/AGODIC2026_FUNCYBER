#Codigo de la api del servidor


from bottle import route, run, post, request
from conndb import CONNINFO
import psycopg

@route('/cakeisalie')
def cakeisalie():
        return {"yes":"cake is a lie!!"}

@post('/isensor')
def isensor():
        query = """
        INSERT INTO sensores
        VALUES (default,%s, %s, NOW());
        """
        print ("==>",request.json)
        print ("=",type(request.json))
        if len(request.json) !=2 :
                        return {"R":"400"}
        print ("-->",request.json)
        with psycopg.connect(CONNINFO) as conn:
                        with conn.cursor() as cur:
                                        cur.execute(query, request.json)
        return{"R": 200}
        #pass
run(host='0.0.0.0', port=6666, server = 'gunicorn',
keyfile= '../../certs/138.68.46.218-key.pem',certfile='../../certs/138.68.46.218.pem', debug = 1)