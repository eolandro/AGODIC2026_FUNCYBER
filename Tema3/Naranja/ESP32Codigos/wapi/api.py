from bottle import route,request,post,run
from conndb import CONNINFO
import psycopg

@route('/cakeisalie')
def cakeisalie():
    return {"Yes":"The Cake is a Lie!!"}

@post("/isensor")
def isensor():
        query = """
        INSERT INTO sensores(Equipo, Temperatura, FECHAHORA)
        VALUES (%s,%s,NOW());
        """
        print("==>", request.json)
        print("=", type(request.json))
        if len(request.json) !=2:
                return {"R":"400"}
        print("-->", request.json)
        with psycopg.connect(CONNINFO) as conn:
                with conn.cursor() as cur:
                        cur.execute(query, request.json)
        return {"R":"200"}
run(