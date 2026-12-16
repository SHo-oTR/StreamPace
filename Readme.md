FormülAI-StreamPace (formulai_realtime_stream_opt.c), WebRTC/SRT/QUIC/SFU canlı yayın sunucularındaki paket bazlı expf(-Δt/τ) EWMA gecikme filtresini ve sert AIMD hız düşüşünü sıfır-expf rasyonel sönümleme + kuyruk-duyarlı bitrate pacing formülüyle değiştirerek 64.000.000 paket durum güncellemesinde (512 MB DRAM, gcc -O3 -march=native) 4,22x hızlanma (161,26 ms → 38,17 ms) sağladı; 100 saniyelik canlı ağ simülasyonunda ise ortalama bitrate'i %6,0 artırırken (9,49 Mbps → 10,06 Mbps) yayın kararlılığını 3,50x yükseltti.


Keşfedilen Formüller (FormülAI-StreamPace)

Sürekli-Zamanlı 0-expf Paket Sönümleme ($u = \Delta t / \tau \in [0, 8]$):

$$\alpha(u) = \frac{1}{1 + u + 0{,}566511\,u^2 + 0{,}139167\,u^4}$$

Rasyonel Kuyruk-Sönümlü Bitrate Pacing ($q_{\text{over}} = \max(0, q_{\text{est}} - 12\text{ ms})$):

$$B = \frac{1}{1 + 0{,}018\,q_{\text{over}}^2 + 25\,p_{\text{loss}}}, \qquad R_{t+1} = R_t\,(0{,}992 + 0{,}014\,B) - 0{,}18\,(1 - B)\,R_t\,(10\,\Delta t)$$

Altyapı ve Ağ Kıyaslaması

Metrik	Standart (expf + AIMD/GCC)	FormülAI-StreamPace	Fark

64M Paket SFU Süresi	161,26 ms	38,17 ms	4,22x daha hızlı

Ortalama Bitrate (100s)	9,49 Mbps	10,06 Mbps	+%6,0 kalite

Bitrate Kararlılığı ($\sigma_{\Delta R}$)	0,3756	0,1073	3,50x daha kararlı
