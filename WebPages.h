 #pragma once
#include <string>

const std::string LOGIN_PAGE = R"WEB(
<!DOCTYPE html>
<html lang="pt-br">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>Login</title>
    <link href="https://cdn.jsdelivr.net/npm/bootstrap@5.3.0/dist/css/bootstrap.min.css" rel="stylesheet">
    <link rel="stylesheet" href="https://cdnjs.cloudflare.com/ajax/libs/font-awesome/6.4.0/css/all.min.css">
    <link href="https://fonts.googleapis.com/css2?family=Inter:wght@400;700;900&display=swap" rel="stylesheet">
    <style>
        :root {
            --bg-main: #050505;
            --bg-card: #0c0c0c;
            --accent: #ffffff;
            --accent-hover: #f0f0f0;
            --text-primary: #ffffff;
            --text-secondary: #888888;
            --border-color: #1a1a1a;
            --input-bg: #0f0f0f;
            --radius-lg: 24px;
            --radius-md: 12px;
        }

        body {
            background-color: var(--bg-main);
            color: var(--text-primary);
            font-family: 'Inter', sans-serif;
            min-height: 100vh;
            display: flex;
            align-items: center;
            justify-content: center;
            background-image:
                radial-gradient(circle at 10% 10%, rgba(255,255,255,0.03) 0%, transparent 40%),
                radial-gradient(circle at 90% 90%, rgba(255,255,255,0.03) 0%, transparent 40%);
            letter-spacing: -0.02em;
            margin: 0;
            padding: 20px;
        }

        .login-card {
            background-color: var(--bg-card);
            border: 1px solid var(--border-color);
            border-radius: var(--radius-lg);
            box-shadow: 0 40px 100px rgba(0,0,0,0.8);
            width: 100%;
            max-width: 400px;
            padding: 3rem;
            backdrop-filter: blur(20px);
            transition: transform 0.4s cubic-bezier(0.2, 0.8, 0.2, 1), border-color 0.4s ease;
            text-align: center;
        }

        @media (max-width: 576px) {
            .login-card {
                padding: 2.5rem 1.5rem;
                border-radius: 20px;
            }
            h3 {
                font-size: 1.75rem;
            }
        }

        .login-card:hover {
            border-color: rgba(255,255,255,0.15);
            transform: translateY(-8px);
        }

        h3 {
            font-weight: 900 !important;
            letter-spacing: -2px;
            margin-bottom: 2.5rem !important;
            font-size: 2.2rem;
            background: linear-gradient(180deg, #fff 0%, #888 100%);
            -webkit-background-clip: text;
            -webkit-text-fill-color: transparent;
        }

        .input-group {
            background-color: var(--input-bg);
            border: 1px solid var(--border-color);
            border-radius: var(--radius-md);
            padding: 4px;
            transition: all 0.3s ease;
        }

        .input-group:focus-within {
            border-color: var(--accent);
            box-shadow: 0 0 0 4px rgba(255,255,255,0.05);
        }

        .input-group-text {
            background-color: transparent;
            border: none;
            color: var(--text-secondary);
            padding-left: 15px;
        }

        .form-control {
            background-color: transparent;
            border: none;
            color: var(--text-primary);
            padding: 12px;
            font-weight: 500;
        }

        .form-control:focus {
            background-color: transparent;
            color: var(--text-primary);
            box-shadow: none;
        }

        .btn-login {
            background-color: var(--accent);
            color: #000;
            border: none;
            border-radius: var(--radius-md);
            padding: 14px;
            font-weight: 800;
            transition: all 0.3s cubic-bezier(0.4, 0, 0.2, 1);
            letter-spacing: 0.5px;
            width: 100%;
            margin-top: 1.5rem;
            cursor: pointer;
            text-transform: uppercase;
            font-size: 0.9rem;
        }

        .btn-login:hover {
            background-color: var(--accent-hover);
            transform: scale(1.02);
            box-shadow: 0 10px 30px rgba(255,255,255,0.15);
        }

        .form-label {
            font-weight: 700;
            letter-spacing: 1px;
            margin-bottom: 10px;
            font-size: 0.7rem;
            color: var(--text-secondary);
            display: block;
            text-align: left;
            text-transform: uppercase;
            padding-left: 5px;
        }
    </style>
</head>
<body>
    <div class="login-card">
        <h3>Flaccidware</h3>
        <form action="/login" method="POST">
            <div class="mb-4 text-start">
                <label class="form-label">Acesso ao Painel</label>
                <div class="input-group">
                    <span class="input-group-text"><i class="fas fa-user-shield"></i></span>
                    <input type="text" name="username" class="form-control" placeholder="Usuário" required>
                </div>
            </div>
            <button type="submit" class="btn btn-login">
                Entrar <i class="fas fa-chevron-right ms-2" style="font-size: 0.8rem;"></i>
            </button>
        </form>
    </div>
</body>
</html>
)WEB";

const std::string DASHBOARD_PART1 = R"WEB(
<!DOCTYPE html>
<html lang="pt-br">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>Remote Dashboard</title>
    <link href="https://cdn.jsdelivr.net/npm/bootstrap@5.3.0/dist/css/bootstrap.min.css" rel="stylesheet">
    <link rel="stylesheet" href="https://cdnjs.cloudflare.com/ajax/libs/font-awesome/6.4.0/css/all.min.css">
    <link href="https://fonts.googleapis.com/css2?family=Inter:wght@400;500;600;700;800;900&display=swap" rel="stylesheet">
    <style>
        :root {
            --sidebar-bg: #080808;
            --main-bg: #050505;
            --accent: #ffffff;
            --accent-hover: #f0f0f0;
            --text-primary: #ffffff;
            --text-secondary: #777777;
            --border-color: #151515;
            --card-bg: #0d0d0d;
            --active-bg: #111111;
            --glass-bg: rgba(255, 255, 255, 0.02);
            --glass-border: rgba(255, 255, 255, 0.05);
            --radius-xl: 30px;
            --radius-lg: 20px;
            --radius-md: 12px;
        }

        body {
            background-color: var(--main-bg);
            color: var(--text-primary);
            font-family: 'Inter', sans-serif;
            overflow-x: hidden;
            letter-spacing: -0.02em;
            background-image:
                radial-gradient(circle at 0% 0%, rgba(255,255,255,0.03) 0%, transparent 40%),
                radial-gradient(circle at 100% 100%, rgba(255,255,255,0.03) 0%, transparent 40%);
            margin: 0;
        }

        .mobile-header {
            display: none;
            background: var(--sidebar-bg);
            padding: 20px;
            border-bottom: 1px solid var(--border-color);
            position: fixed;
            top: 0;
            width: 100%;
            z-index: 1001;
            justify-content: space-between;
            align-items: center;
            backdrop-filter: blur(20px);
        }

        .mobile-header h4 { margin: 0; font-weight: 900; font-size: 1.1rem; letter-spacing: -1px; }
        .mobile-header span { color: var(--text-secondary); font-weight: 400; }
        .mobile-toggle { background: none; border: none; color: white; font-size: 1.2rem; }

        .wrapper {
            display: flex;
            width: 100%;
            align-items: stretch;
        }

        #sidebar {
            min-width: 280px;
            max-width: 280px;
            background: var(--sidebar-bg);
            color: var(--text-primary);
            height: 100vh;
            position: fixed;
            border-right: 1px solid var(--border-color);
            z-index: 1000;
            transition: all 0.4s cubic-bezier(0.4, 0, 0.2, 1);
        }

        #content {
            width: 100%;
            padding: 60px 80px;
            min-height: 100vh;
            margin-left: 280px;
            transition: all 0.4s cubic-bezier(0.4, 0, 0.2, 1);
        }

        @media (max-width: 992px) {
            .mobile-header { display: flex; }
            #sidebar { margin-left: -280px; }
            #sidebar.active { margin-left: 0; }
            #content { padding: 100px 20px 40px 20px; margin-left: 0; }
        }

        .sidebar-header {
            padding: 60px 30px;
            text-align: center;
        }

        .sidebar-header h4 { margin-bottom: 0; font-weight: 900; font-size: 1.6rem; letter-spacing: -1.5px; }
        .sidebar-header span { color: var(--text-secondary); font-weight: 400; }

        .feature-card {
            background: var(--card-bg);
            border: 1px solid var(--border-color);
            border-radius: var(--radius-lg);
            overflow: hidden;
            height: 100%;
            transition: all 0.3s ease;
        }

        .feature-card:hover {
            border-color: var(--glass-border);
            transform: translateY(-4px);
            box-shadow: 0 20px 40px rgba(0,0,0,0.4);
        }

        .feature-header {
            padding: 20px 25px;
            font-weight: 700;
            font-size: 0.75rem;
            letter-spacing: 1.5px;
            text-transform: uppercase;
            color: var(--text-secondary);
            border-bottom: 1px solid var(--border-color);
            display: flex;
            align-items: center;
        }

        .feature-header i { font-size: 0.9rem; margin-right: 12px; color: var(--accent); }

        .feature-body { padding: 25px; }

        .custom-switch {
            padding-left: 0;
            display: flex;
            align-items: center;
            justify-content: space-between;
            margin-bottom: 15px;
        }

        .custom-switch .form-check-input {
            width: 44px;
            height: 24px;
            background-color: #1a1a1a;
            background-image: none;
            border: 1px solid #252525;
            cursor: pointer;
            margin-left: 0;
            border-radius: 20px;
            position: relative;
            transition: all 0.3s ease;
            appearance: none;
        }

        .custom-switch .form-check-input:checked {
            background-color: var(--accent);
            border-color: var(--accent);
        }

        .custom-switch .form-check-input::after {
            content: "";
            position: absolute;
            top: 3px;
            left: 3px;
            width: 16px;
            height: 16px;
            background-color: #555;
            border-radius: 50%;
            transition: all 0.3s cubic-bezier(0.4, 0, 0.2, 1);
        }

        .custom-switch .form-check-input:checked::after {
            left: 23px;
            background-color: #000;
        }

        .custom-switch .form-check-label {
            font-weight: 500;
            font-size: 0.95rem;
            color: var(--text-secondary);
            cursor: pointer;
            order: -1;
        }

        .custom-switch .form-check-input:checked + .form-check-label { color: var(--text-primary); }

        .keybind-section {
            background: rgba(255, 255, 255, 0.02);
            border: 1px solid var(--border-color);
            border-radius: var(--radius-md);
            padding: 20px;
            margin-top: 10px;
        }

        .keybind-label {
            font-size: 0.65rem;
            text-transform: uppercase;
            letter-spacing: 1px;
            color: var(--text-secondary);
            margin-bottom: 8px;
            font-weight: 700;
            display: block;
        }

        .custom-select {
            background-color: #0a0a0a !important;
            border: 1px solid #1a1a1a !important;
            color: #fff !important;
            border-radius: 10px !important;
            font-size: 0.8rem !important;
            padding: 10px !important;
            cursor: pointer;
            transition: all 0.3s ease;
            width: 100%;
            outline: none;
            appearance: none;
            background-image: url("data:image/svg+xml,%3csvg xmlns='http://www.w3.org/2000/svg' viewBox='0 0 16 16'%3e%3cpath fill='none' stroke='%23888' stroke-linecap='round' stroke-linejoin='round' stroke-width='2' d='m2 5 6 6 6-6'/%3e%3c/svg%3e");
            background-repeat: no-repeat;
            background-position: right 12px center;
            background-size: 12px;
        }

        .custom-select:hover {
            border-color: #333 !important;
        }

        .custom-select:focus {
            border-color: var(--accent) !important;
            box-shadow: 0 0 0 4px rgba(255, 255, 255, 0.03) !important;
        }

        .color-edit4 {
            background: rgba(255, 255, 255, 0.02);
            border: 1px solid #1a1a1a;
            border-radius: 14px;
            padding: 14px;
            display: grid;
            gap: 10px;
        }

        .color-edit4-header {
            display: flex;
            justify-content: space-between;
            align-items: center;
            gap: 10px;
        }

        .color-edit4-preview {
            width: 34px;
            height: 34px;
            border-radius: 8px;
            border: 1px solid rgba(255, 255, 255, 0.12);
            background: rgba(255, 255, 255, 0.1);
            box-shadow: inset 0 1px 2px rgba(0,0,0,0.2);
        }

        .color-edit4-body {
            display: grid;
            gap: 10px;
        }

        .color-picker {
            width: 100%;
            height: 46px;
            padding: 0;
            border-radius: 12px;
            border: 1px solid #1a1a1a;
            background: #0c0c0c;
            cursor: pointer;
        }

        .color-edit4-alpha {
            display: flex;
            align-items: center;
            gap: 10px;
        }

        .color-edit4-alpha input[type="range"] {
            flex: 1;
            appearance: none;
            height: 6px;
            border-radius: 999px;
            background: linear-gradient(90deg, rgba(255,255,255,0.85), rgba(255,255,255,0.2));
            outline: none;
            margin: 0;
        }

        .color-edit4-alpha input[type="range"]::-webkit-slider-thumb {
            appearance: none;
            width: 18px;
            height: 18px;
            border-radius: 50%;
            background: #fff;
            box-shadow: 0 2px 10px rgba(0,0,0,0.35);
            cursor: pointer;
            border: 1px solid rgba(255,255,255,0.12);
        }

        .color-edit4-alpha input[type="range"]::-moz-range-thumb {
            width: 18px;
            height: 18px;
            border-radius: 50%;
            background: #fff;
            border: 1px solid rgba(255,255,255,0.12);
            cursor: pointer;
        }

        .color-edit4-alpha-value {
            min-width: 48px;
            text-align: right;
            color: var(--text-secondary);
            font-size: 0.8rem;
            font-weight: 700;
        }

        /* SpinBot slider styles */
        .g9-range {
            -webkit-appearance: none;
            width: 100%;
            height: 10px;
            background: linear-gradient(90deg, #d3d3d3 0%, #6b6b6b 100%);
            border-radius: 8px;
            outline: none;
            margin-top: 6px;
        }
        .g9-range::-webkit-slider-thumb {
            -webkit-appearance: none;
            width: 18px;
            height: 18px;
            border-radius: 50%;
            background: #f5f5f5;
            border: 2px solid #6b6b6b;
            box-shadow: 0 2px 6px rgba(0,0,0,0.25);
            cursor: pointer;
        }
        .g9-range::-moz-range-thumb {
            width: 18px;
            height: 18px;
            border-radius: 50%;
            background: #f5f5f5;
            border: 2px solid #6b6b6b;
            box-shadow: 0 2px 6px rgba(0,0,0,0.25);
            cursor: pointer;
        }

        .btn-g9 {
            background: #111;
            color: #fff;
            font-weight: 700;
            border-radius: var(--radius-md);
            border: 1px solid var(--border-color);
            padding: 12px;
            font-size: 0.8rem;
            transition: all 0.3s ease;
            text-transform: uppercase;
            letter-spacing: 1px;
        }

        .btn-g9:hover {
            background: var(--accent);
            color: #000;
            border-color: var(--accent);
            transform: translateY(-2px);
            box-shadow: 0 10px 20px rgba(255,255,255,0.1);
        }

        #sidebar ul.components { padding: 20px 15px; }
        #sidebar ul li { margin-bottom: 8px; list-style: none; }
        #sidebar ul li a {
            padding: 14px 20px;
            font-size: 0.9rem;
            display: flex;
            align-items: center;
            color: var(--text-secondary);
            text-decoration: none;
            transition: all 0.3s ease;
            font-weight: 500;
            border-radius: var(--radius-md);
            cursor: pointer;
            border: 1px solid transparent;
        }

        #sidebar ul li a i { width: 20px; margin-right: 12px; font-size: 1.1rem; opacity: 0.5; transition: 0.3s; }
        
        #sidebar ul li a:hover {
            color: var(--text-primary);
            background: var(--glass-bg);
            transform: translateX(5px);
        }

        #sidebar ul li a.active {
            background: linear-gradient(180deg, #e9e9e9 0%, #dcdcdc 100%);
            color: #0b0b0b;
            font-weight: 700;
            box-shadow: 0 8px 18px rgba(0,0,0,0.08);
        }

        #sidebar ul li a.active i { opacity: 1; color: #111; }

        .btn-logout {
            position: absolute;
            bottom: 40px;
            width: calc(100% - 40px);
            left: 20px;
            padding: 14px;
            border-radius: var(--radius-md);
            font-weight: 700;
            font-size: 0.85rem;
            border: 1px solid #221111;
            color: #ff4444;
            background: rgba(255, 68, 68, 0.02);
            text-decoration: none;
            display: flex;
            align-items: center;
            justify-content: center;
            gap: 10px;
            transition: 0.3s;
            text-transform: uppercase;
            letter-spacing: 1px;
        }

        .btn-logout:hover {
            background: #ff4444;
            color: #fff;
            border-color: #ff4444;
            box-shadow: 0 10px 20px rgba(255,68,68,0.2);
        }

        .tab-content { display: none; }
        .tab-content.active { display: block; animation: slideUp 0.5s cubic-bezier(0.2, 0.8, 0.2, 1); }

        .sub-tabs {
)WEB";

const std::string DASHBOARD_PART2 = R"WEB(
            display: flex;
            gap: 8px;
            margin-bottom: 22px;
            flex-wrap: nowrap;
            background: rgba(255,255,255,0.02);
            border-radius: 8px;
            border: 1px solid rgba(255,255,255,0.04);
            padding: 6px;
            overflow: visible;
            width: fit-content;
            align-items: center;
        }

        .sub-tab {
            display: inline-flex;
            align-items: center;
            justify-content: center;
            background: transparent;
            border: none;
            color: var(--text-secondary);
            padding: 8px 26px;
            cursor: pointer;
            font-weight: 800;
            font-size: 1rem;
            letter-spacing: 0.4px;
            transition: all 0.16s cubic-bezier(.2,.9,.2,1);
            min-width: 140px;
            text-align: center;
            border-radius: 5px;
            box-shadow: none;
        }

        .sub-tab.active {
            background: linear-gradient(180deg, #e6e6e6 0%, #d8d8d8 100%);
            color: #0b0b0b;
            box-shadow: 0 6px 18px rgba(0,0,0,0.14);
            transform: none;
            margin: 0;
        }

        .sub-pane { display: none; }
        .sub-pane.active { display: block; }

        @keyframes slideUp { from { opacity: 0; transform: translateY(20px); } to { opacity: 1; transform: translateY(0); } }

        @keyframes pulse {
            0%, 100% { opacity: 1; }
            50% { opacity: 0.3; }
        }

        .connection-status-disconnected {
            border-color: #4d1a1a !important;
            color: #f87171 !important;
            background: rgba(248, 113, 113, 0.08) !important;
        }

        .connection-status-disconnected i {
            animation: none !important;
        }

        .fw-900 { font-weight: 900 !important; }
        .fw-300 { font-weight: 300 !important; }

        #notification-container {
            position: fixed;
            top: 30px;
            right: 30px;
            z-index: 9999;
            display: flex;
            flex-direction: column;
            gap: 15px;
            pointer-events: none;
        }

        .notify {
            min-width: 320px;
            background: rgba(10, 10, 10, 0.85);
            backdrop-filter: blur(15px);
            border: 1px solid var(--border-color);
            border-radius: var(--radius-md);
            padding: 18px 25px;
            color: #fff;
            box-shadow: 0 20px 40px rgba(0,0,0,0.6);
            display: flex;
            align-items: center;
            gap: 15px;
            transform: translateX(120%);
            transition: all 0.5s cubic-bezier(0.2, 0.8, 0.2, 1);
            pointer-events: auto;
            position: relative;
            overflow: hidden;
        }

        .notify::before {
            content: "";
            position: absolute;
            left: 0;
            top: 0;
            height: 100%;
            width: 4px;
            background: var(--accent);
        }

        .notify.active { transform: translateX(0); }
        .notify.leaving { transform: translateX(120%); opacity: 0; }

        .notify-icon {
            display: none;
        }

        .notify-content { flex: 1; }
        .notify-title {
            font-weight: 800;
            font-size: 0.85rem;
            text-transform: uppercase;
            letter-spacing: 1px;
            margin-bottom: 2px;
            display: block;
        }
        .notify-msg {
            font-size: 0.8rem;
            color: var(--text-secondary);
            font-weight: 500;
        }

        .notify-close {
            background: none;
            border: none;
            color: var(--text-secondary);
            cursor: pointer;
            font-size: 0.9rem;
            padding: 5px;
            transition: 0.3s;
        }
        .notify-close:hover { color: #fff; }
    </style>
</head>
)WEB";

inline std::string GetDashboardPage() {
    return DASHBOARD_PART1 + DASHBOARD_PART2;
}

