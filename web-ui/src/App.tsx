import React, { useState, useEffect } from 'react';
import { 
  Activity, 
  ArrowUpRight, 
  ArrowDownRight, 
  Zap, 
  Shield, 
  Database,
  LayoutDashboard,
  BarChart3,
  TrendingUp,
  Settings,
  Bell
} from 'lucide-react';
import { motion, AnimatePresence } from 'framer-motion';

const App = () => {
  const [activeTab, setActiveTab] = useState('Buy');
  const [price, setPrice] = useState('42085.40');
  const [amount, setAmount] = useState('0.00');
  const [notif, setNotif] = useState<{msg: string, type: 'success' | 'error'} | null>(null);
  const [orderType, setOrderType] = useState('Limit');
  const balance = 128432; // Mock balance for percentage calculations
  const currentBtcPrice = 42085.40;

  const handlePercentage = (pct: number) => {
    const amountToBuy = (balance * (pct / 100)) / currentBtcPrice;
    setAmount(amountToBuy.toFixed(4));
  };

  const handleExecute = async () => {
    try {
      const response = await fetch('http://localhost:8080/api/order', {
        method: 'POST',
        headers: { 'Content-Type': 'application/json' },
        body: JSON.stringify({
          user_id: "trader_1",
          price: parseFloat(price),
          quantity: parseFloat(amount),
          side: activeTab === 'Buy' ? 0 : 1,
          type: orderType
        })
      });
      const data = await response.json();
      if (response.ok) {
        setNotif({ msg: `${orderType} ${activeTab} Placed Successfully!`, type: 'success' });
      } else {
        setNotif({ msg: data.error || 'Execution Failed', type: 'error' });
      }
    } catch (err) {
      setNotif({ msg: 'Backend not connected. Check if Gateway is running.', type: 'error' });
    }
    setTimeout(() => setNotif(null), 3000);
  };

  return (
    <div className="flex h-screen bg-background text-white overflow-hidden font-sans selection:bg-primary/30">
      {/* Notification Toast */}
      <AnimatePresence>
        {notif && (
          <motion.div 
            initial={{ opacity: 0, y: -20 }}
            animate={{ opacity: 1, y: 0 }}
            exit={{ opacity: 0, y: -20 }}
            className={`fixed top-6 left-1/2 -translate-x-1/2 z-50 px-6 py-3 rounded-xl border backdrop-blur-md shadow-2xl ${
              notif.type === 'success' ? 'bg-secondary/20 border-secondary/50 text-secondary' : 'bg-accent/20 border-accent/50 text-accent'
            }`}
          >
            <div className="flex items-center space-x-3">
              {notif.type === 'success' ? <Zap size={18} /> : <Shield size={18} />}
              <span className="font-bold tracking-wide uppercase text-xs">{notif.msg}</span>
            </div>
          </motion.div>
        )}
      </AnimatePresence>

      {/* Sidebar */}
      <div className="w-16 flex flex-col items-center py-8 border-r border-white/5 space-y-8 bg-surface/50 backdrop-blur-md">
        <div className="p-3 bg-primary/20 rounded-xl">
          <Zap className="w-6 h-6 text-primary fill-current" />
        </div>
        <div className="flex flex-col space-y-4">
          <SidebarIcon icon={<LayoutDashboard size={20} />} active={true} />
          <SidebarIcon icon={<BarChart3 size={20} />} active={false} />
          <SidebarIcon icon={<TrendingUp size={20} />} active={false} />
          <SidebarIcon icon={<Shield size={20} />} active={false} />
          <SidebarIcon icon={<Database size={20} />} active={false} />
        </div>
        <div className="mt-auto flex flex-col space-y-4">
          <SidebarIcon icon={<Bell size={20} />} active={false} />
          <SidebarIcon icon={<Settings size={20} />} active={false} />
        </div>
      </div>

      {/* Main Content */}
      <div className="flex-1 flex flex-col p-6 space-y-6 overflow-hidden">
        {/* Header */}
        <header className="flex justify-between items-center">
          <div className="flex items-center space-x-4">
            <h1 className="text-2xl font-bold tracking-tight text-white">Lumina-X <span className="text-primary font-light text-sm ml-2">v2.0 PRO</span></h1>
            <div className="flex items-center space-x-2 px-3 py-1 bg-secondary/10 rounded-full border border-secondary/20">
              <div className="w-2 h-2 rounded-full bg-secondary animate-pulse" />
              <span className="text-xs font-medium text-secondary">LIVE: MATCHING ENGINE ACTIVE</span>
            </div>
          </div>
          <div className="flex items-center space-x-6 text-sm font-medium">
            <div className="flex flex-col items-end">
              <span className="text-muted text-[10px] uppercase">Latency</span>
              <span className="text-primary tracking-wider">742ns (P99)</span>
            </div>
            <div className="flex flex-col items-end border-l border-white/10 pl-6">
              <span className="text-muted text-[10px] uppercase">Throughput</span>
              <span className="text-secondary tracking-wider">1.2M ops/sec</span>
            </div>
            <button className="px-4 py-2 bg-primary rounded-lg text-white font-bold hover:shadow-[0_0_20px_rgba(59,130,246,0.4)] transition-all">
              Connected
            </button>
          </div>
        </header>

        {/* Dashboard Grid */}
        <div className="flex-1 grid grid-cols-12 gap-6 overflow-hidden">
          {/* Order Book */}
          <div className="col-span-3 flex flex-col space-y-4 overflow-hidden">
            <div className="glass-card flex-1 flex flex-col p-4 overflow-hidden">
              <div className="flex justify-between items-center mb-4">
                <h3 className="text-sm font-bold uppercase tracking-wider text-white">Order Book</h3>
                <span className="text-xs text-muted">BTC/USDT</span>
              </div>
              <div className="flex justify-between text-[10px] text-muted uppercase font-bold px-2 mb-2">
                <span>Price</span>
                <span>Size</span>
                <span>Sum</span>
              </div>
              {/* Asks */}
              <div className="flex-1 overflow-hidden flex flex-col-reverse">
                {[...Array(12)].map((_, i) => (
                  <div key={i} className="order-book-row group">
                    <span className="text-accent font-medium">{42100 + i * 2}</span>
                    <span className="text-slate-400">{(Math.random() * 2).toFixed(3)}</span>
                    <span className="text-slate-500">{(15 + i * 1.5).toFixed(1)}</span>
                    <div className="absolute inset-0 bg-accent/5 opacity-0 group-hover:opacity-100 -z-10" style={{ width: `${Math.random() * 80}%`, left: 'auto', right: 0 }} />
                  </div>
                ))}
              </div>
              {/* Spread */}
              <div className="py-3 flex justify-center items-center bg-white/5 my-2 rounded-lg border-y border-white/5">
                <span className="text-lg font-bold text-white mr-2">42,085.40</span>
                <ArrowUpRight className="text-secondary w-4 h-4" />
              </div>
              {/* Bids */}
              <div className="flex-1 overflow-hidden flex flex-col">
                {[...Array(12)].map((_, i) => (
                  <div key={i} className="order-book-row group">
                    <span className="text-secondary font-medium">{42080 - i * 2}</span>
                    <span className="text-slate-400">{(Math.random() * 2).toFixed(3)}</span>
                    <span className="text-slate-500">{(12 + i * 1.2).toFixed(1)}</span>
                    <div className="absolute inset-0 bg-secondary/5 opacity-0 group-hover:opacity-100 -z-10" style={{ width: `${Math.random() * 80}%` }} />
                  </div>
                ))}
              </div>
            </div>
          </div>

          {/* Chart & Trades */}
          <div className="col-span-6 flex flex-col space-y-6 overflow-hidden">
            <div className="glass-card flex-[2] p-4 relative overflow-hidden">
              <div className="flex justify-between items-center mb-4">
                <div className="flex space-x-4 items-center">
                  <div className="flex space-x-1">
                    {['1M', '5M', '15M', '1H', '4H', '1D'].map(tf => (
                      <button key={tf} className={`px-2 py-1 text-[10px] rounded transition-all ${tf === '15M' ? 'bg-primary text-white' : 'hover:bg-white/5 text-muted'}`}>{tf}</button>
                    ))}
                  </div>
                </div>
                <div className="flex items-center space-x-2 text-xs">
                  <span className="text-muted">Vol:</span>
                  <span className="text-white">1.24B</span>
                </div>
              </div>
              {/* Simulated Chart Placeholder */}
              <div className="flex-1 w-full bg-surface/30 rounded-xl flex items-center justify-center border border-white/5">
                <Activity className="w-12 h-12 text-primary opacity-20 animate-pulse" />
                <div className="absolute bottom-10 left-10 text-[10px] text-muted font-mono leading-relaxed">
                  // MATCHING ENGINE TRACE<br/>
                  [INF] MATCH ID: 9x88231<br/>
                  [INF] LATENCY: 422ns<br/>
                  [INF] ROCKSDB PERSIST: OK
                </div>
              </div>
            </div>
            
            {/* Recent Trades */}
            <div className="glass-card flex-1 p-4 overflow-hidden">
              <h3 className="text-sm font-bold uppercase tracking-wider text-white mb-4">Recent Trades</h3>
              <div className="overflow-hidden h-full">
                <table className="w-full text-xs font-mono text-left">
                  <thead>
                    <tr className="text-muted border-b border-white/5 pb-2">
                      <th className="font-medium pb-2">Price</th>
                      <th className="font-medium pb-2 text-right">Size</th>
                      <th className="font-medium pb-2 text-right">Time</th>
                    </tr>
                  </thead>
                  <tbody>
                    {[...Array(10)].map((_, i) => (
                      <tr key={i} className="border-b border-white/[0.02]">
                        <td className={`py-2 ${i % 3 === 0 ? 'text-accent' : 'text-secondary'}`}>42,084.{(Math.random() * 99).toFixed(0)}</td>
                        <td className="py-2 text-right text-slate-300">{(Math.random() * 0.5).toFixed(4)}</td>
                        <td className="py-2 text-right text-muted">14:52:{10+i}</td>
                      </tr>
                    ))}
                  </tbody>
                </table>
              </div>
            </div>
          </div>

          {/* Execution Panel */}
          <div className="col-span-3 space-y-6">
            <div className="glass-card p-5">
              <div className="flex bg-surface/50 p-1 rounded-xl mb-6">
                <button 
                  onClick={() => setActiveTab('Buy')}
                  className={`flex-1 py-2 rounded-lg text-xs font-bold transition-all ${activeTab === 'Buy' ? 'bg-secondary text-white shadow-lg shadow-secondary/20' : 'text-muted hover:text-white'}`}
                >
                  BUY
                </button>
                <button 
                  onClick={() => setActiveTab('Sell')}
                  className={`flex-1 py-2 rounded-lg text-xs font-bold transition-all ${activeTab === 'Sell' ? 'bg-accent text-white shadow-lg shadow-accent/20' : 'text-muted hover:text-white'}`}
                >
                  SELL
                </button>
              </div>

              <div className="space-y-4">
                <div className="flex space-x-1">
                  {['Limit', 'Market', 'Stop'].map(type => (
                    <button 
                      key={type} 
                      onClick={() => setOrderType(type)}
                      className={`flex-1 py-1.5 border rounded-md text-[10px] font-medium transition-all ${orderType === type ? 'bg-primary/20 border-primary text-primary' : 'bg-white/5 border-white/10 text-slate-300 hover:bg-white/10'}`}
                    >
                      {type}
                    </button>
                  ))}
                </div>

                <div className="space-y-2">
                  <label className="text-[10px] text-muted uppercase font-bold pl-1">Price</label>
                  <div className="relative">
                    <input 
                      type="text" 
                      value={price}
                      onChange={(e) => setPrice(e.target.value)}
                      className="w-full bg-surface/80 border border-white/10 rounded-xl px-4 py-3 text-sm focus:outline-none focus:border-primary/50 text-white font-mono" 
                      placeholder="42,085.40" 
                    />
                    <span className="absolute right-4 top-3.5 text-xs text-muted">USDT</span>
                  </div>
                </div>

                <div className="space-y-2">
                  <label className="text-[10px] text-muted uppercase font-bold pl-1">Amount</label>
                  <div className="relative">
                    <input 
                      type="text" 
                      value={amount}
                      onChange={(e) => setAmount(e.target.value)}
                      className="w-full bg-surface/80 border border-white/10 rounded-xl px-4 py-3 text-sm focus:outline-none focus:border-primary/50 text-white font-mono" 
                      placeholder="0.00" 
                    />
                    <span className="absolute right-4 top-3.5 text-xs text-muted">BTC</span>
                  </div>
                </div>

                <div className="grid grid-cols-4 gap-2 pt-2">
                  {[25, 50, 75, 100].map(pct => (
                    <button 
                      key={pct} 
                      onClick={() => handlePercentage(pct)}
                      className="py-1 bg-white/5 rounded text-[10px] text-muted hover:bg-white/10 transition-colors"
                    >
                      {pct === 100 ? 'MAX' : `${pct}%`}
                    </button>
                  ))}
                </div>

                <button 
                  onClick={handleExecute}
                  className={`w-full py-4 mt-4 rounded-xl text-white font-bold tracking-widest text-sm transition-all hover:scale-[1.02] active:scale-95 shadow-xl ${activeTab === 'Buy' ? 'bg-secondary hover:shadow-secondary/30' : 'bg-accent hover:shadow-accent/30'}`}
                >
                  {activeTab === 'Buy' ? `EXECUTE ${orderType.toUpperCase()} LONG` : `EXECUTE ${orderType.toUpperCase()} SHORT`}
                </button>
              </div>
            </div>

            <div className="glass-card p-4 space-y-4">
              <h3 className="text-xs font-bold uppercase tracking-widest text-muted">Risk Manager</h3>
              <div className="space-y-3">
                <RiskIndicator label="Balance" value="$128,432" percent={85} color="bg-primary" />
                <RiskIndicator label="Exposure" value="1.2 BTC" percent={40} color="bg-secondary" />
                <RiskIndicator label="Margin Usage" value="0.5x" percent={15} color="bg-accent" />
              </div>
            </div>
          </div>
        </div>
      </div>
    </div>
  );
};

interface SidebarIconProps {
  icon: React.ReactNode;
  active: boolean;
}

const SidebarIcon: React.FC<SidebarIconProps> = ({ icon, active }) => (
  <div className={`p-3 rounded-xl transition-all cursor-pointer ${active ? 'bg-primary text-white shadow-[0_0_15px_rgba(59,130,246,0.5)]' : 'text-muted hover:text-white hover:bg-white/5'}`}>
    {icon}
  </div>
);

interface RiskIndicatorProps {
  label: string;
  value: string;
  percent: number;
  color: string;
}

const RiskIndicator: React.FC<RiskIndicatorProps> = ({ label, value, percent, color }) => (
  <div className="space-y-1">
    <div className="flex justify-between items-center text-[10px] font-bold">
      <span className="text-muted">{label}</span>
      <span className="text-white">{value}</span>
    </div>
    <div className="w-full h-1 bg-white/5 rounded-full overflow-hidden">
      <motion.div 
        initial={{ width: 0 }}
        animate={{ width: `${percent}%` }}
        className={`h-full ${color}`} 
      />
    </div>
  </div>
);

export default App;
