const chat = document.getElementById('chat');
const input = document.getElementById('input');
const sendBtn = document.getElementById('sendBtn');
const downloadBtn = document.getElementById('downloadBtn');
const statusDot = document.getElementById('statusDot');
const statusText = document.getElementById('statusText');
const len = document.getElementById('len');
const countsDiv = document.getElementById('countsDiv');
const joinModal = document.getElementById('joinModal');
const usernameField = document.getElementById('usernameField');
const roleSelect = document.getElementById('roleSelect');
const joinBtn = document.getElementById('joinBtn');
const waitingMsg = document.getElementById('waitingMsg');
let socket;
let username = '';
let role = '';
const serverUrl = 'ws://localhost:8080/chat-protocol';
let messageLog = [];
let currentRoomStatus = { readers: 0, writers: 0, hasWriter: false };
function formatTimestamp() {
  const now = new Date();
  return now.toLocaleTimeString();
}

function appendMessage(msg) {
  // Store original message in log for download (includes timestamp)
  messageLog.push(msg);

  // Remove timestamp for display (e.g., anything in parentheses at the end)
  let dispMsg = msg.replace(/\s*\([^)]+\)\s*$/, '');

  const messageDiv = document.createElement('div');
  messageDiv.className = msg.startsWith('System:') ? 'message system-msg' : 'message';
  const parts = dispMsg.split(':');
  if (parts.length > 1 && !dispMsg.startsWith('System:')) {
    messageDiv.innerHTML = `<b>${parts[0].trim()}</b>: ${parts.slice(1).join(':').trim()}`;
  } else {
    messageDiv.textContent = dispMsg;
  }
  chat.prepend(messageDiv);
}


function updateEntryState() {
  const r = roleSelect.value;
  let message = '';
  let joinable = !!usernameField.value.trim();
  if (currentRoomStatus.hasWriter) {
    if (r === 'writer') {
      message = "A writer is inside, please wait.";
      joinable = false;
    } else {
      message = "A writer is inside, you cannot join as reader now.";
      joinable = false;
    }
  } else if (currentRoomStatus.readers > 0) {
    if (r === 'writer') {
      message = "Readers are currently inside, you cannot join as writer.";
      joinable = false;
    }
  }
  waitingMsg.textContent = message;
  joinBtn.disabled = !joinable;
}
roleSelect.onchange = updateEntryState;
usernameField.oninput = updateEntryState;
function updateRoomStatus(readers, writers) {
  currentRoomStatus.readers = readers;
  currentRoomStatus.writers = writers;
  currentRoomStatus.hasWriter = writers > 0;
  updateEntryState();
}
function connect() {
  socket = new WebSocket(serverUrl);
  socket.onopen = () => {
    statusText.textContent = 'Connected';
    statusDot.style.background = '#00c853';
    updateInputState();
    socket.send('username:' + username.trim());
    socket.send('role:' + role.trim());
    appendMessage(`System: Connected as ${username} (${role})`);
  };
  socket.onmessage = e => {
    if (
      e.data.startsWith("SYSTEM_COUNTS:") ||
      e.data.startsWith("ROLE_CONFIRMED:") ||
      e.data.startsWith("ROLE_DENIED:")
    ) {
      if (e.data.startsWith("SYSTEM_COUNTS:")) {
        const parts = e.data.split(':');
        if (parts.length === 3) {
          updateRoomStatus(+parts[1], +parts[2]);
          countsDiv.textContent = `Readers: ${parts[1]} | Writers: ${parts[2]}`;
        }
      } else if (e.data.startsWith("ROLE_CONFIRMED:writer") || e.data.startsWith("ROLE_CONFIRMED:reader")) {
        role = e.data.includes("writer") ? "writer" : "reader";
        updateInputState();
        joinModal.style.display = 'none';
      } else if (e.data.startsWith("ROLE_DENIED:")) {
        waitingMsg.textContent = e.data.substring(12);
        joinBtn.disabled = true;
        joinModal.style.display = 'block';
      }
    }
    else if (e.data.includes("\n")) {
      chat.innerHTML = "";
      messageLog = [];
      let lines = e.data.trim().split('\n');
      lines.forEach(line => {
        if (line.trim().length) appendMessage(line);
      });
    } else {
      let incomingMessage = e.data.trim();
      let incomingContent = incomingMessage.replace(/\[.?\]\s/g, "");
      let isDuplicate = false;
      for (let i = messageLog.length - 1; i >= Math.max(0, messageLog.length - 5); i--) {
        let loggedContent = messageLog[i].replace(/\[.?\]\s/g, "").trim();
        if (incomingContent === loggedContent) {
          isDuplicate = true;
          break;
        }
      }
      if (!isDuplicate) {
        appendMessage(incomingMessage);
      }
    }
  };
  socket.onclose = () => {
    statusText.textContent = 'Disconnected';
    statusDot.style.background = '#e48759';
    input.disabled = true;
    sendBtn.disabled = true;
    appendMessage('System: Disconnected from server.');
    joinModal.style.display = 'block';
  };
  socket.onerror = () => appendMessage('System: WebSocket error.');
}
function updateInputState() {
  if (role.toLowerCase() === 'writer' && socket && socket.readyState === WebSocket.OPEN) {
    input.disabled = false;
    sendBtn.disabled = false;
  } else {
    input.disabled = true;
    sendBtn.disabled = true;
  }
}
joinBtn.onclick = () => {
  username = usernameField.value.trim();
  role = roleSelect.value.trim();
  if (!username) {
    alert('Please enter username.');
    return;
  }
  connect();
  joinModal.style.display = 'none';
};
sendBtn.onclick = () => {
  const msg = input.value.trim();
  if (msg && socket && socket.readyState === WebSocket.OPEN) {
    socket.send(msg);
    input.value = '';
    len.textContent = '0';
  }
};
input.addEventListener('input', () => {
  len.textContent = input.value.length;
});
downloadBtn.onclick = () => {
  const blob = new Blob([messageLog.join('\n')], { type: 'text/plain' });
  const url = URL.createObjectURL(blob);
  const a = document.createElement('a');
  a.href = url;
  a.download = 'chat_history.txt';
  document.body.appendChild(a);
  a.click();
  document.body.removeChild(a);
  URL.revokeObjectURL(url);
};

updateEntryState();
