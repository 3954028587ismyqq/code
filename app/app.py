from flask import Flask, render_template_string, request, redirect, url_for, session
from supabase_client import supabase

app = Flask(__name__)
# Flask 的 session 需要加密，随便写一个密钥即可（生产环境请放入 .env）
app.secret_key = "my-secret-key-123"

# 公共页面
@app.route('/')
def index():
    # 查数据库
    response = supabase.table("instruments").select("*").execute()
    instruments = response.data

    # 判断是否登录
    user = session.get('user_email')
    nav = f"<p>当前用户: {user} | <a href='/logout'>登出</a></p>" if user else "<p><a href='/login'>登录</a> | <a href='/register'>注册</a></p>"

    html = """
    {{ nav|safe }}
    <h1>乐器列表</h1>
    <ul>
    {% for item in instruments %}
        <li>{{ item.name }}</li>
    {% endfor %}
    </ul>
    """
    return render_template_string(html, instruments=instruments, nav=nav)

# 注册页面
@app.route('/register', methods=['GET', 'POST'])
def register():
    if request.method == 'POST':
        email = request.form['email']
        password = request.form['password']
        try:
            # 调用 Supabase Auth 注册
            res = supabase.auth.sign_up({"email": email, "password": password})
            if res.user:
                return "注册成功！<a href='/login'>去登录</a>"
        except Exception as e:
            return f"注册失败: {e}"
    return """
        <h2>注册</h2>
        <form method="post">
            Email: <input type="email" name="email" required><br><br>
            Password: <input type="password" name="password" required><br><br>
            <button type="submit">注册</button>
        </form>
    """

# 登录页面
@app.route('/login', methods=['GET', 'POST'])
def login():
    if request.method == 'POST':
        email = request.form['email']
        password = request.form['password']
        try:
            # 调用 Supabase Auth 登录
            res = supabase.auth.sign_in_with_password({"email": email, "password": password})
            # 登录成功后，把用户信息存入 Flask session
            session['access_token'] = res.session.access_token
            session['user_email'] = res.user.email
            return redirect(url_for('index'))
        except Exception as e:
            return f"登录失败: {e}"
    return """
        <h2>登录</h2>
        <form method="post">
            Email: <input type="email" name="email" required><br><br>
            Password: <input type="password" name="password" required><br><br>
            <button type="submit">登录</button>
        </form>
    """

# 登出
@app.route('/logout')
def logout():
    supabase.auth.sign_out()  # 通知 Supabase 吊销当前会话
    session.clear()           # 清空 Flask 本地的 session
    return redirect(url_for('index'))

if __name__ == '__main__':
    app.run(debug=True)