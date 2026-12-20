# ROBOMINI · 拾取小车底盘中期仿真

## 1. 现有资料与范围

来源：机械组底盘.zip（5 个 SolidWorks 原生文件）以及前一版本的《底盘适配与中期考核说明.pdf》第 2 页。原生文件不可在本环境直接转换为可编辑模型。此处 **重新用基本几何建立简化底盘**，不是 CAD 原件的精确转换。

| 参数 | 数值 | 来源 |
|---|---:|---|
| 底板长 × 最大宽 | 250 × 180 mm | 机械说明 |
| 轴距 | 200 mm | 机械说明 |
| 轮径 | 80 mm | 机械说明 |
| 底板上表面离地 | 70 mm | 机械说明 |
| 轮组外宽 | 286 mm | 机械说明 |
| 轮宽 | 暂取 36 mm | 仿真假设 |
| 左右轮中心距 | 暂取 250 mm | 由假定轮宽及外宽计算 |
| 总质量 | 暂取 10 kg | 设计估算，非实测 |

Gazebo 用球形碰撞体和方向相关的摩擦近似麦轮滚子，具备四独立旋转关节、MecanumDrive 与 JointStatePublisher。外观采用简化底板、轮组、电机、电池及主控板。未建模夹爪和升降机构。没有验证爬坡、碰撞稳定性、真实扭矩/电流等。

## 2. 立即运行的离线备用展示（Windows）

在解压文件夹内双击 quick_demo.html。无需网络、Ubuntu、安装工具。
- W/S 前进/后退，A/D 横移，Q/E 原地转向，X 停止。
- 鼠标点击对应按钮；改变目标速度滑块；也可以点击自动演示。
- 曲线显示一阶电机模型和 PI 速度闭环；四轮显示模拟反馈和 PWM。可导出 CSV。
- 属于二维运动学 + 简化电机模型仿真，不是 Gazebo 物理仿真，不是实物/编码器/无线遥控器。

## 3. Gazebo Harmonic（WSL2 Ubuntu 22.04 或 24.04）

Windows 文件管理器打开已经解压的项目根目录（应同时看到 world.sdf 和 control.py），点击地址栏，输入 powershell 并回车。执行：

```powershell
wsl -l -v
wsl
```

确认进入 Ubuntu WSL2（不是其他发行版）。WSL 通常继承 Windows 当前目录，运行如下命令检查：

```bash
pwd
ls
lsb_release -ds
gz sim --versions
```

如果 world.sdf 不在当前目录，返回 Windows 的正确目录再运行 wsl，或者使用 cd /mnt/c/... 进入文件夹。目录名中有空格需加双引号。

如果已经显示 8.x 版本（Harmonic），执行：

```bash
gz sim --force-version 8 -r world.sdf
```

若三维窗口没有出现，请记录完整报错，不要不断重装系统。对于图形问题可以先用以下命令尝试软件渲染（性能可能较低）：

```bash
LIBGL_ALWAYS_SOFTWARE=1 gz sim --force-version 8 -r world.sdf --render-engine ogre
```

如果没有安装 Gazebo，且系统确实是 Ubuntu 22.04 / 24.04，可以按官方文档安装（安装需联网、磁盘空间和 sudo 权限；不要在截止前无限等待）。不需要安装 ROS2。
官方说明：https://gazebosim.org/docs/harmonic/install_ubuntu/

```bash
sudo apt update
sudo apt install -y curl lsb-release gnupg git python3
sudo curl https://packages.osrfoundation.org/gazebo.gpg --output /usr/share/keyrings/pkgs-osrf-archive-keyring.gpg
echo "deb [arch=$(dpkg --print-architecture) signed-by=/usr/share/keyrings/pkgs-osrf-archive-keyring.gpg] https://packages.osrfoundation.org/gazebo/ubuntu-stable $(lsb_release -cs) main" | sudo tee /etc/apt/sources.list.d/gazebo-stable.list > /dev/null
sudo apt update
sudo apt install gz-harmonic
```

### 启动控制

保持 Gazebo 窗口运行。另开 PowerShell，进入同一文件夹，再输入 wsl。执行：

```bash
python3 control.py --demo
```

自动演示六个方向，每次持续 2 秒并发送停止；可录屏。或手动选择命令：

```bash
python3 control.py
```

然后输入 w / s / a / d / q / e / x，每次回车。速度控制参数可通过 --speed 0.32 --seconds 2 调整。输入 exit 退出。

检查话题及实际仿真状态（另开终端）：

```bash
gz topic -l
gz topic -e -t /model/pickup_chassis/joint_states
```

Ctrl+C 结束打印。control.py 打印的是计算的目标转速，不是关节测量值。Gazebo 的 JointStatePublisher 才输出模型关节状态。用 odometry 话题可检查模型的估计速度和位姿。

```bash
gz topic -e -t /model/pickup_chassis/odometry
```

### 已做的测试
- world.sdf XML 解析和关节清单静态检查。
- Python 四轮逆运动学单元测试：python3 control.py --self-test。
- HTML JS 语法检查和 PI 数学模型数值测试。
- 此环境没有 Gazebo，未完成运行时 SDF 物理测试、真实 CAD 导入或 GUI 测试；须在 WSL 验证。浏览器 GUI 测试环境无法启动 Chromium，需要用户打开页面实测。

## 4. Wokwi 电控演示（任务 2、4、5 的补充）

wokwi/ 包含根据此前已跑通的程序重建的两个文件，未在当前环境重新编译。优先保留用户已验证、已保存的原 Wokwi 项目。STM32 Blue Pill 使用旋钮调整目标 RPM，用虚拟摇杆前后左右，串口向电脑输出四轮模拟速度。没有真实编码器反馈；串口接收此前未验证成功。未完成实际遥控器配对/协议解包。

## 5. Git（任务 6）

在项目目录使用以下命令建立自己的 Git 提交记录，并向团队确认仓库地址。不要提交其他组员的原生 CAD 文件或私密配置，除非他们同意。
```bash
git init
git add .
git commit -m "Add pickup chassis simulation and control demo"
git log --oneline
```
若 Git 提示缺少 identity，设置自己的姓名和邮件（本仓库配置即可）再 commit：
```bash
git config user.name "你的姓名"
git config user.email "你的邮箱"
```
若已有团队仓库，按组长指定分支合并本项目代码；如果没有，可创建 GitHub / Gitee 仓库后 git remote add origin <仓库地址>，git branch -M main，git push -u origin main。保留仓库链接和提交历史供组长提交。

## 6. 中期视频建议

1. 运行原 Wokwi 项目，操作摇杆和旋钮，展示串口速度输出与停车归零。
2. 运行 Gazebo，展示简化小车六个方向运动和关节话题；若 Gazebo 无法启动，用 quick_demo.html 作为软件仿真补充，明确不是物理仿真。
3. 展示 Git 提交历史与仓库链接。
4. 与组长合并相关技术文档、代码、展示视频并统一提交。
   
考核截图：任务2（3分）串口调试；任务4（10分）底盘速度控制；任务5（10分）远程速度或角度控制；任务6（3分）Git；目标争取相应分值，不代表现有仿真可拿满分。任务1（对频及解包）尚未实际验证；任务3（云台角度）由其他组员负责。截图总列出39分，等级表B为21–30分。“仿真认可”需由验收人员确认。

参考: https://gazebosim.org/api/sim/8/classgz_1_1sim_1_1systems_1_1MecanumDrive.html
方向相关摩擦参考: https://github.com/gazebosim/gz-sim/issues/2261 ，https://github.com/MOGI-ROS/Week-3-4-Gazebo-basics （仅参考控制接口与物理参数方法，项目几何与软件代码独立编写）。
