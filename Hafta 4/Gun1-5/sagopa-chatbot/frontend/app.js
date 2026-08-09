const API_URL = "http://localhost:8000/api/v1/chat";
const USER_ID = "kullanici";

const chatBox = document.getElementById("chat-box");
const messageInput = document.getElementById("message-input");
const sendButton = document.getElementById("send-button");

// Enter tuşu ile mesaj gönderme
messageInput.addEventListener("keypress", function (e) {
    if (e.key === "Enter") {
        sendMessage();
    }
});

// Buton ile mesaj gönderme
sendButton.addEventListener("click", sendMessage);

async function sendMessage() {
    const text = messageInput.value.trim();
    if (!text) return;

    messageInput.value = "";

    // Welcome mesajını kaldır
    const welcome = document.querySelector(".welcome-message");
    if (welcome) {
        welcome.style.animation = "welcomeFadeOut 0.3s ease forwards";
        setTimeout(() => welcome.remove(), 300);
    }

    // Kullanıcı mesajını ekle
    appendMessage(text, "user");

    // Yükleniyor göstergesi
    const loadingId = showLoading();

    try {
        const response = await fetch(API_URL, {
            method: "POST",
            headers: {
                "Content-Type": "application/json"
            },
            body: JSON.stringify({
                user_id: USER_ID,
                message: text
            })
        });

        const data = await response.json();

        removeLoading(loadingId);

        if (response.ok && data.status === "success") {
            appendMessage(data.reply, "ai", data.chunks_info);
        } else {
            appendMessage("Bir hata oluştu. Lütfen tekrar deneyin.", "ai");
        }
    } catch (error) {
        console.error("API Hatası:", error);
        removeLoading(loadingId);
        appendMessage("Sunucuya bağlanılamadı. API'nin çalıştığından emin olun.", "ai");
    }
}

function appendMessage(text, sender, chunksInfo = null) {
    const msgDiv = document.createElement("div");
    msgDiv.classList.add("message");

    if (sender === "user") {
        msgDiv.classList.add("user-message");
        msgDiv.innerHTML = `
            <div class="avatar">👤</div>
            <div class="content">
                <p>${escapeHTML(text)}</p>
            </div>
        `;
    } else {
        msgDiv.classList.add("ai-message");

        const safeText = escapeHTML(text);
        const formattedText = safeText
            .replace(/\*\*(.*?)\*\*/g, '<strong>$1</strong>')
            .replace(/\n/g, '<br>');

        // Kaynaklar (chunk'lar) bölümü — açılır/kapanır
        let chunksHTML = '';
        if (chunksInfo && chunksInfo.length > 0) {
            const chunkId = "chunks-" + Date.now();
            chunksHTML = `
                <div class="chunks-container">
                    <button class="chunks-toggle" onclick="toggleChunks('${chunkId}', this)">
                        <span class="arrow">▶</span> Kullanılan Kaynaklar (${chunksInfo.length} şarkı)
                    </button>
                    <div id="${chunkId}" class="chunks-list">
                        ${chunksInfo.map(chunk => `
                            <div class="chunk-item">
                                <span class="chunk-title">🎵 ${escapeHTML(chunk.title)}</span>
                                <p class="chunk-text">${escapeHTML(chunk.text)}</p>
                            </div>
                        `).join('')}
                    </div>
                </div>
            `;
        }

        msgDiv.innerHTML = `
            <div class="avatar">🎤</div>
            <div class="content">
                <p>${formattedText}</p>
                ${chunksHTML}
            </div>
        `;
    }

    chatBox.appendChild(msgDiv);
    scrollToBottom();
}

// Kaynakları aç/kapa
function toggleChunks(id, btn) {
    const list = document.getElementById(id);
    const isOpen = list.classList.contains("expanded");

    if (isOpen) {
        list.classList.remove("expanded");
        btn.classList.remove("open");
    } else {
        list.classList.add("expanded");
        btn.classList.add("open");
    }
}

function showLoading() {
    const loadingId = "loading-" + Date.now();
    const msgDiv = document.createElement("div");
    msgDiv.classList.add("message", "ai-message");
    msgDiv.id = loadingId;

    msgDiv.innerHTML = `
        <div class="avatar">🎤</div>
        <div class="content">
            <div class="typing-indicator">
                <div class="typing-dot"></div>
                <div class="typing-dot"></div>
                <div class="typing-dot"></div>
            </div>
        </div>
    `;

    chatBox.appendChild(msgDiv);
    scrollToBottom();

    return loadingId;
}

function removeLoading(id) {
    const el = document.getElementById(id);
    if (el) {
        el.remove();
    }
}

function scrollToBottom() {
    const chatContainer = document.querySelector(".chat-container");
    chatContainer.scrollTop = chatContainer.scrollHeight;
}

function escapeHTML(str) {
    return str.replace(/[&<>'"]/g,
        tag => ({
            '&': '&amp;',
            '<': '&lt;',
            '>': '&gt;',
            "'": '&#39;',
            '"': '&quot;'
        }[tag] || tag)
    );
}

// Welcome fade-out animation (CSS'e eklenir)
const styleSheet = document.createElement("style");
styleSheet.textContent = `
    @keyframes welcomeFadeOut {
        from { opacity: 1; transform: translateY(0); }
        to { opacity: 0; transform: translateY(-10px); }
    }
`;
document.head.appendChild(styleSheet);
