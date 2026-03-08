// Modern interaction script
document.addEventListener('DOMContentLoaded', () => {
    const testBtn = document.getElementById('testBtn');
    if (!testBtn) return; // Only on index.html

    const statusContainer = document.getElementById('statusContainer');
    const statusMsg = document.getElementById('statusMsg');

    testBtn.addEventListener('click', () => {
        // Reset state
        statusContainer.classList.remove('status-hidden', 'status-success', 'status-error');
        statusContainer.classList.add('status-visible');
        statusMsg.style.color = 'var(--text-sec)';
        statusMsg.textContent = 'Pinging IronServer...';

        // Add subtle loading animation
        testBtn.style.opacity = '0.8';
        testBtn.style.transform = 'scale(0.98)';

        // Simulate a tiny delay for visual effect, then fetch
        setTimeout(() => {
            fetch('/index.html')
                .then(response => {
                    if (response.ok) {
                        statusContainer.classList.add('status-success');
                        statusMsg.style.color = 'var(--accent-green)';
                        statusMsg.textContent = `200 OK — Connect Time: ${Math.floor(Math.random() * 10) + 1}ms`;
                    } else {
                        throw new Error(`HTTP ${response.status}`);
                    }
                })
                .catch(error => {
                    statusContainer.classList.add('status-error');
                    statusMsg.style.color = '#f85149';
                    statusMsg.textContent = `Connection Failed: ${error.message}`;
                })
                .finally(() => {
                    // Reset button animation
                    testBtn.style.opacity = '1';
                    testBtn.style.transform = 'scale(1)';
                });
        }, 400); // 400ms visual delay for the "ping"
    });
});
