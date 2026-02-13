/*******************************************************************************
**                                                                            **
**                     Jiedi(China nanjing)Ltd.                               **
**	               创建：夏曹俊，此代码可用作为学习参考                       **
*******************************************************************************/

/*****************************FILE INFOMATION***********************************
**
** Project       : FFmpeg
** Description   : FFMPEG项目创建示例
** Contact       : xiacaojun@qq.com
**        博客   : http://blog.csdn.net/jiedichina
**		视频课程 
** 网易云课堂	http://study.163.com/u/xiacaojun
** 腾讯课堂		https://jiedi.ke.qq.com/
** csdn学院		http://edu.csdn.net/lecturer/lecturer_detail?lecturer_id=961
** 51cto学院	https://edu.51cto.com/sd/07beb
** 下载最新的ffmpeg版本 http://www.ffmpeg.club
**
**   老夏课堂交流群 ：296249312 
**   老夏课堂网址：www.laoxiaketang.com
**   微信公众号  : jiedi2007
**		头条号	 : 夏曹俊
**
*******************************************************************************/
//！！！！！！！！！ 老夏课堂交流群 ：296249312 


#include <iostream>
extern "C" 
{
#include <libavcodec/avcodec.h>
#include "libavformat/avformat.h"
#include "libavutil/rational.h" // 用于av_q2d函数
}
#pragma comment(lib,"avcodec.lib")
#pragma comment(lib,"avformat.lib")
#pragma comment(lib,"avutil.lib")
#pragma comment(lib,"avcodec.lib")
using namespace std;
double r2d(AVRational r) {
	// 防除0：如果分母为0，返回0；否则返回 分子/分母 的浮点值
	return r.den == 0 ? 0.0 : (double)r.num / r.den;
}
int main(int argc, char *argv[])
{
	/*cout << "Test FFmpeg.club " << endl;
#ifdef WIN32
	cout << "32 位程序" << endl;
#else
	cout << "64 位程序" << endl;
#endif
	cout << avcodec_configuration() << endl;*/


	cout << "Test Demux FFmpeg.club" << endl;
	const char* path = "v1080.mp4";
	//初始化封装库
	av_register_all();
	//初始化网络库（可以打开 rtsp rtmp http 协议的流媒体视频）
	avformat_network_init();
	//参数设置
	AVDictionary* opts = NULL;
	//设置rtsp流以tcp协议打开
	av_dict_set(&opts, "rtsp_transport", "tcp", 0);
	//网络延时时间
	av_dict_set(&opts, "max_delay", "500", 0);

	//解封装上下文
	AVFormatContext* ic = NULL;

	int re = avformat_open_input(
	&ic,
	path,
	0,
	&opts
	);

	if (re != 0)
	{
		char buf[1024] = { 0 };
		av_strerror(re, buf, sizeof(buf) - 1);
		cout << "open " << path << "failed !" << buf<< endl;
		getchar();
		return -1;
	}
	cout << "open " << path << "success !" << endl;

	//*
	//获取流信息	
	re = avformat_find_stream_info(ic, 0);
	//总时长 毫秒
	int totalMs = ic->duration / (AV_TIME_BASE / 1000);
	cout << "totalMs =" << totalMs << endl;
	//*
	//打印视频流获取详细信息	
	av_dump_format(ic,0,path,0);  

	//区分音视频
	int videoStream = 0;
	int audioStream = 1;
	//获取音视频流信息（遍历，函数获取）
	for (int i = 0; i < ic->nb_streams; i++)
	{
		AVStream* as = ic->streams[i];
		cout << "format = " << av_get_sample_fmt_name((AVSampleFormat)as->codecpar->format) << endl;
		cout << "codeid = " << as->codecpar->codec_id << endl;
		//音频
		if (as->codecpar->codec_type == AVMEDIA_TYPE_AUDIO)
		{
			audioStream = i;
			cout << i << "音频信息" << endl;
			//采样率（Sample Rate） 也叫 “取样率”，单位是 赫兹（Hz），它表示：每秒钟对模拟音频信号进行 “采样” 的次数。
			cout << "sample_rate = " << as->codecpar->sample_rate << endl;
		/*
		*sample_rate 中文译作采样率，是音频领域最基础也是最核心的参数之一。
		简单来说，它表示每秒钟对模拟音频信号进行采样的次数，单位是 赫兹（Hz）。你可以把它理解为：
		模拟音频是连续的声波，就像一条平滑的曲线
		采样就是用一个个离散的 “点” 去描述这条曲线
		采样率越高，每秒的 “点” 就越多，音频还原度就越高，但数据量也越大
		*/
			cout << "channels = " << as->codecpar->channels << endl;
			//单通道的样本数 一帧数据
			cout << "frame_size = " << as->codecpar->frame_size << endl;
			//一帧的大小=1024*2(通道数)*2（16位或者32位）=4096 ;fps=sample_rate/frame_size=48000/1024;
			//fps不一样，因此音视频要分开做缓存；
			// 音频帧率（比如 46.875 FPS）和视频帧率（比如 25/30 FPS）不一致，且音频的时间戳对齐要求更高，因此必须分开维护音频缓存和视频缓存，避免音视频不同步，这个结论完全正确。
		}


		//视频
		else if (as->codecpar->codec_type == AVMEDIA_TYPE_VIDEO)
		{
			videoStream = i; 
			cout << i<<"视频信息" << endl;
			cout << "width = " << as->codecpar->width << endl;
			cout << "height = " << as->codecpar->height << endl;
			AVRational fps = as->avg_frame_rate;
			if (fps.den != 0) { // 直接判断分母是否不为0，等价于 av_q_is_valid()
				double fps_val = av_q2d(fps);
				cout << "平均帧率：" << fps_val << " fps" << endl;
			}
			else {
				// 处理非法情况：给默认值或提示
				cout << "帧率参数非法（分母为0），使用默认帧率 25 fps" << endl;
				double fps_val = 25.0; // 兜底默认值
			}


		}

	
	}
	//获取视频流 （第二种方式）
	videoStream = av_find_best_stream(ic, AVMEDIA_TYPE_VIDEO, -1, -1, NULL, 0);
	
	AVPacket* pkt = av_packet_alloc();
	for (;;)
	{
		int re =av_read_frame(ic, pkt);
		if (re != 0)
		{
			//结尾循环播放
			cout << "=================end==================" << endl;
			int ms = 3000;//三秒位置 根据时间基数转换
			long long pos = (double)ms / (double)r2d(ic->streams[pkt->stream_index]->time_base) * 1000;
			av_seek_frame(ic, videoStream, pos, AVSEEK_FLAG_BACKWARD | AVSEEK_FLAG_FRAME);
			continue;
		}
		//
		cout <<"pkt->size =" << pkt->size << endl;
		//显示时间
		cout << "pkt->pts =" << pkt->pts << endl;
		//转换为毫秒  方便音视频同步
		cout << "pkt->pts ms=" <<pkt->pts* (r2d(ic->streams[pkt->stream_index]->time_base)*1000) << endl; //将 PTS 从 “时间基单位” 转换为 “秒”
		//解码时间
		cout << "pkt->dts =" << pkt->dts << endl;
		if (pkt->stream_index == videoStream)
		{
			cout << "图像" << endl;
		}
		if (pkt->stream_index == audioStream)
		{
			cout << "音频" << endl;
		}
		//释放引用计数-1 ，为0释放空间；
		av_packet_unref(pkt);
	}
	//释放
	av_packet_free(&pkt);
	if (ic)
	{
		//释放封装上下文，把ic设为0
		avformat_close_input(&ic);

	}
	getchar();
	return 0;
}