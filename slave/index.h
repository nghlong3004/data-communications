#ifndef INDEX_H
#define INDEX_H

const char index_html[] PROGMEM = R"rawliteral(
<!DOCTYPE HTML>
<html>

<head>
    <meta name="viewport" content="width=device-width, initial-scale=1">
    <meta charset="UTF-8">
    <title>ESP32 MONITOR</title>
    <meta name="theme-color" content="#050505">
    <style>
        :root {
            --bg-dark: #050505;
            --card-bg: rgba(20, 20, 20, 0.6);
            --text-main: #ffffff;
            --text-sub: #888888;
            --border: rgba(255, 255, 255, 0.1);
            --border-strong: rgba(255, 255, 255, 0.25);
            --status-ok: #00ff88;
            --status-bad: #ff4d4d;
            --shadow: 0 20px 50px rgba(0, 0, 0, 0.5);
            --neon-temp: #ff5e3a;
            --neon-hum: #00d2ff;
        }

        body {
            font-family: 'Segoe UI', Roboto, Helvetica, Arial, sans-serif;
            background-color: var(--bg-dark);
            color: var(--text-main);
            margin: 0;
            padding: 20px;
            background-image: radial-gradient(circle at 50% 30%, #1a1a1a 0%, #000000 100%);
            min-height: 100vh;
            display: flex;
            flex-direction: column;
            align-items: center;
            -webkit-font-smoothing: antialiased;
            -moz-osx-font-smoothing: grayscale;
        }

        header {
            width: 100%;
            max-width: 800px;
            display: flex;
            justify-content: space-between;
            align-items: center;
            margin-bottom: 40px;
            padding-bottom: 20px;
            border-bottom: 1px solid var(--border);
        }

        .brand {
            font-size: 1.5rem;
            font-weight: 800;
            letter-spacing: 2px;
            color: var(--text-main);
            text-transform: uppercase;
        }

        .header-right {
            display: flex;
            flex-direction: column;
            align-items: flex-end;
            gap: 6px;
        }

        .live-indicator {
            display: inline-flex;
            align-items: center;
            gap: 8px;
            font-size: 0.9rem;
            font-weight: 700;
            color: var(--status-ok);
            text-shadow: 0 0 10px rgba(0, 255, 136, 0.35);
            padding: 6px 10px;
            border: 1px solid rgba(0, 255, 136, 0.25);
            border-radius: 999px;
            background: rgba(0, 255, 136, 0.06);
            user-select: none;
        }

        .live-indicator.offline {
            color: var(--status-bad);
            border-color: rgba(255, 77, 77, 0.25);
            background: rgba(255, 77, 77, 0.06);
            text-shadow: 0 0 10px rgba(255, 77, 77, 0.2);
        }

        .blink {
            width: 10px;
            height: 10px;
            border-radius: 50%;
            background: currentColor;
            box-shadow: 0 0 10px currentColor;
            animation: blinker 1.5s linear infinite;
        }

        .last-updated {
            font-size: 0.85rem;
            color: var(--text-sub);
            max-width: 40ch;
            text-align: right;
        }

        .container {
            display: flex;
            flex-wrap: wrap;
            justify-content: center;
            gap: 30px;
            width: 100%;
            max-width: 900px;
        }

        .card {
            flex: 1 1 350px;
            background: var(--card-bg);
            border: 1px solid var(--border);
            border-radius: 20px;
            padding: 40px 30px;
            text-align: center;
            position: relative;
            overflow: hidden;
            backdrop-filter: blur(15px);
            -webkit-backdrop-filter: blur(15px);
            box-shadow: var(--shadow);
            transition: transform 0.3s ease;
        }

        @media (hover: hover) {
            .card:hover {
                transform: translateY(-5px);
                border-color: var(--border-strong);
            }
        }

        .icon {
            font-size: 3rem;
            margin-bottom: 15px;
            display: block;
            opacity: 0.9;
        }

        .label {
            font-size: 1.2rem;
            font-weight: 600;
            color: var(--text-sub);
            text-transform: uppercase;
            letter-spacing: 2px;
            margin-bottom: 10px;
        }

        .value-wrapper {
            display: flex;
            justify-content: center;
            align-items: flex-start;
            margin: 10px 0;
        }

        .value {
            font-size: 7rem;
            font-weight: 700;
            line-height: 1;
            font-variant-numeric: tabular-nums;
        }

        .unit {
            font-size: 2.5rem;
            font-weight: 300;
            margin-top: 15px;
            margin-left: 5px;
            opacity: 0.8;
        }

        .stats {
            display: flex;
            justify-content: space-between;
            margin-top: 30px;
            padding-top: 20px;
            border-top: 1px solid var(--border);
            font-size: 1rem;
            color: var(--text-sub);
        }

        .stat-val {
            font-weight: bold;
            color: #fff;
        }

        .card.temp .value {
            color: var(--neon-temp);
            text-shadow: 0 0 30px rgba(255, 94, 58, 0.6);
        }

        .card.temp .icon {
            text-shadow: 0 0 20px rgba(255, 94, 58, 0.8);
        }

        .card.hum .value {
            color: var(--neon-hum);
            text-shadow: 0 0 30px rgba(0, 210, 255, 0.6);
        }

        .card.hum .icon {
            text-shadow: 0 0 20px rgba(0, 210, 255, 0.8);
        }

        footer {
            margin-top: 50px;
            color: var(--text-sub);
            font-size: 0.85rem;
            opacity: 0.6;
        }

        @keyframes blinker {
            50% {
                opacity: 0;
            }
        }

        @media (prefers-reduced-motion: reduce) {
            .blink {
                animation: none;
            }

            .card {
                transition: none;
            }
        }

        @media (max-width: 600px) {
            .value {
                font-size: 5rem;
            }

            .container {
                gap: 20px;
            }

            .card {
                padding: 30px 20px;
            }

            header {
                margin-bottom: 25px;
            }

            .brand {
                font-size: 1.15rem;
                letter-spacing: 1px;
            }
        }
    </style>
</head>

<body>

    <header>
        <div class="brand">SYSTEM MONITOR</div>
        <div class="header-right">
            <div id="conn" class="live-indicator" role="status" aria-live="polite">
                <div class="blink" aria-hidden="true"></div><span id="connText">ONLINE</span>
            </div>
            <div id="lastUpdated" class="last-updated">Chưa có dữ liệu</div>
        </div>
    </header>

    <div class="container">
        <div class="card temp">
            <span class="icon">☀️</span>
            <div class="label">Nhiệt Độ</div>
            <div class="value-wrapper">
                <span id="temp" class="value" aria-label="Nhiệt độ">--</span><span class="unit">°C</span>
            </div>
            <div class="stats">
                <span>Min: <span id="minT" class="stat-val">--</span></span>
                <span>Max: <span id="maxT" class="stat-val">--</span></span>
            </div>
        </div>

        <div class="card hum">
            <span class="icon">💧</span>
            <div class="label">Độ Ẩm</div>
            <div class="value-wrapper">
                <span id="hum" class="value" aria-label="Độ ẩm">--</span><span class="unit">%</span>
            </div>
            <div class="stats">
                <span>Min: <span id="minH" class="stat-val">--</span></span>
                <span>Max: <span id="maxH" class="stat-val">--</span></span>
            </div>
        </div>
    </div>

    <footer>
        ESP32 NHIET DO VA DO AM AHT30
    </footer>

    <script>
        let minT = 100, maxT = -50, minH = 100, maxH = 0;
        let firstRun = true;
        let pollDelayMs = 2000;
        let consecutiveFailures = 0;
        let retryCountdownId = null;
        let nextPollAtMs = 0;

        const elTemp = document.getElementById("temp");
        const elHum = document.getElementById("hum");
        const elMinT = document.getElementById('minT');
        const elMaxT = document.getElementById('maxT');
        const elMinH = document.getElementById('minH');
        const elMaxH = document.getElementById('maxH');
        const elConn = document.getElementById('conn');
        const elConnText = document.getElementById('connText');
        const elLastUpdated = document.getElementById('lastUpdated');

        function setConnectionState(isOnline, detailText) {
            if (isOnline) {
                elConn.classList.remove('offline');
                elConnText.textContent = 'ONLINE';
            } else {
                elConn.classList.add('offline');
                elConnText.textContent = 'OFFLINE';
            }
            if (detailText) elLastUpdated.textContent = detailText;
        }

        function retryDetailText(failures, secondsRemaining) {
            const safeFailures = Number.isFinite(failures) ? failures : 0;
            const seconds = Math.max(0, Number.isFinite(secondsRemaining) ? secondsRemaining : 0);
            if (safeFailures > 0) return `Mất kết nối (${safeFailures}) — thử lại sau ${seconds}s`;
            return `Mất kết nối — thử lại sau ${seconds}s`;
        }

        function stopRetryCountdown() {
            if (retryCountdownId !== null) {
                clearInterval(retryCountdownId);
                retryCountdownId = null;
            }
        }

        function startRetryCountdown() {
            stopRetryCountdown();
            const tick = () => {
                const remainingMs = Math.max(0, nextPollAtMs - Date.now());
                const seconds = Math.ceil(remainingMs / 1000);
                elLastUpdated.textContent = retryDetailText(consecutiveFailures, seconds);
                if (remainingMs <= 0) stopRetryCountdown();
            };
            tick();
            retryCountdownId = setInterval(tick, 250);
        }

        function formatTime(d) {
            const hh = String(d.getHours()).padStart(2, '0');
            const mm = String(d.getMinutes()).padStart(2, '0');
            const ss = String(d.getSeconds()).padStart(2, '0');
            return `${hh}:${mm}:${ss}`;
        }

        async function fetchWithTimeout(url, timeoutMs) {
            const controller = new AbortController();
            const id = setTimeout(() => controller.abort(), timeoutMs);
            try {
                const res = await fetch(url, { signal: controller.signal, cache: 'no-store' });
                return res;
            } finally {
                clearTimeout(id);
            }
        }

        function updateStats(t, h) {
            if (isNaN(t) || isNaN(h)) return;
            if (firstRun) { minT = t; maxT = t; minH = h; maxH = h; firstRun = false; }
            else {
                if (t < minT) minT = t; if (t > maxT) maxT = t;
                if (h < minH) minH = h; if (h > maxH) maxH = h;
            }

            elMinT.innerText = minT.toFixed(1) + '°';
            elMaxT.innerText = maxT.toFixed(1) + '°';
            elMinH.innerText = minH.toFixed(0) + '%';
            elMaxH.innerText = maxH.toFixed(0) + '%';
        }

        async function pollOnce() {
            stopRetryCountdown();
            try {
                const response = await fetchWithTimeout("/readings", 2500);
                if (!response.ok) throw new Error(`HTTP ${response.status}`);
                const obj = await response.json();

                const t = parseFloat(obj.temperature);
                const h = parseFloat(obj.humidity);
                if (isNaN(t) || isNaN(h)) throw new Error('Invalid sensor values');

                elTemp.innerText = t.toFixed(1);
                elHum.innerText = h.toFixed(0);
                updateStats(t, h);

                consecutiveFailures = 0;
                pollDelayMs = 2000;
                setConnectionState(true, `Cập nhật lúc ${formatTime(new Date())}`);
            } catch (err) {
                consecutiveFailures++;
                pollDelayMs = Math.min(15000, 2000 + consecutiveFailures * 1500);
                setConnectionState(false);
                nextPollAtMs = Date.now() + pollDelayMs;
                startRetryCountdown();
            } finally {
                if (consecutiveFailures === 0) nextPollAtMs = Date.now() + pollDelayMs;
                setTimeout(pollOnce, pollDelayMs);
            }
        }

        pollOnce();
    </script>
</body>

</html>
)rawliteral";

#endif