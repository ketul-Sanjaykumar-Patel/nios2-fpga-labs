//-------------------------------------------------------
//		IP_BGR.v
//
//-------------------------------------------------------

`timescale 1 ps / 1 ps
module IP_BGR (
		input  wire        Resetn,			//    Reset_Inp.reset_n
		input  wire        Clock,			//    Clock_Inp.clk
		input  wire        Cpu_ChipSel,		//             .chipselect
		input  wire [ 3:0] Cpu_Addrs,		// avalon_slave.address
		input  wire        Cpu_Read,		//             .read
		input  wire        Cpu_Write,		//             .write
		output wire [31:0] Cpu_DataRd,		//             .readdata
		input  wire [31:0] Cpu_DataWr		//             .writedata
	);

reg [31:0] 	ValueBGR;
reg [31:0] 	result;
reg [7:0]	Min, Max;

reg [7:0] 	b, g, r;
reg [3:0] 	State;
reg [31:0] 	Y;

always@(posedge Clock)
begin
	if (Resetn == 0) 
	begin
		State <= 0;
		Max   <= 254;
		Min   <= 1;
	end 
	else 
	begin
		if (State == 0)
		begin
			State <= 1;		result <= 0;
		end 
		else if (State == 1)	//-------- etat -----------
		begin
			if (Cpu_ChipSel == 1 && Cpu_Write == 1)
			begin
				b <= Cpu_DataWr[23:16];   g <= Cpu_DataWr[15:8];   r <= Cpu_DataWr[7:0];
				State <= 2;
			end
			else if (Cpu_ChipSel == 1 && Cpu_Read == 1 && Cpu_Addrs == 'h1)
			begin
				 result <= 'h12345678;	State <= 4;
			end
			else if (Cpu_ChipSel == 1 && Cpu_Read == 1 && Cpu_Addrs == 'h2)
			begin
				result <= 'h87654321;	State <= 4;
			end
			else if (Cpu_ChipSel == 1 && Cpu_Read == 1 && Cpu_Addrs == 'h3)
			begin
				result <= 'h56781234;	State <= 4;
			end
			else
			begin
				State <= 1;		// Stay in this state
			end
		end 
		else if (State == 2)	//-------- Comput L----------
		begin
			Y <= (120 * r + 80 * g + 56 * b) >> 8;
			State <= 3;
		end 
		else if (State == 3)	//-------- R = G = B = L to have gray level -----------
		begin
			result <= (Y | (Y << 8) | (Y << 16));
			State  <= 4;
		end 
		else if (State >= 4)	//-------- Waiting -----------
		begin
			State <= 1;
		end 
	end
end

assign  Cpu_DataRd = result;

endmodule
