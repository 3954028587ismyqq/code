import os
from dotenv import load_dotenv
from supabase import create_client, Client

# 读取 .env 文件中的环境变量
load_dotenv()

# 从环境变量中获取 URL 和 Key
url: str = os.environ.get("SUPABASE_URL")
key: str = os.environ.get("SUPABASE_KEY")

# 创建 Supabase 客户端实例
supabase: Client = create_client(url, key)
