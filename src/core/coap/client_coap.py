import asyncio
from aiocoap import Context, Message, GET

ESP = "coap://172.20.10.6"


async def requete(ctx, route):
    reponse = await ctx.request(Message(code=GET, uri=ESP + route)).response
    print(route, "->", reponse.payload.decode())


async def main():
    ctx = await Context.create_client_context()
    await requete(ctx, "/routes")
    await requete(ctx, "/allumer")
    await requete(ctx, "/led")
    await requete(ctx, "/distance")
    await requete(ctx, "/eteindre")
    await ctx.shutdown()


asyncio.run(main())
