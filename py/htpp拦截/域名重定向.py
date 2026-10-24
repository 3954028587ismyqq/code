import asyncio
from mitmproxy import options, http
from mitmproxy.tools.dump import DumpMaster


class APIRecorder:
    TARGET = "1480.cn"

    def request(self, flow: http.HTTPFlow):
        if flow.request.pretty_host == self.TARGET:
            return

        flow.request.scheme = "https"
        flow.request.host   = self.TARGET
        flow.request.port   = 443
        flow.request.headers["Host"] = self.TARGET
        #flow.response = http.Response.make(
        #    404,
        #    b"<h1>404 NO Found</h1>",
        #    {"Content-Type": "text/html; charset=utf-8"},
        #)


async def main():
    opts = options.Options(
        listen_host="127.0.0.1",
        listen_port=8080,
        mode=["local"],
        ssl_insecure=True,
    )

    # 此时已处于事件循环中，get_running_loop() 可以正常工作
    m = DumpMaster(opts, with_termlog=False, with_dumper=False)
    m.addons.add(APIRecorder())

    try:
        await m.run()
    except KeyboardInterrupt:
        print("已退出。")
    finally:
        m.shutdown()


if __name__ == "__main__":
    asyncio.run(main())
