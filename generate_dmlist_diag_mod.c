#include <stdio.h>
#include <stdlib.h>
#include <math.h>

/* Little program to generate sigproc style dmlist accounting for
   diagonal DMs and minimum step size of 2*t_samp instead of t_samp 
   R.P. Eatough 2024 */


int main()
{
        FILE *outfile;
        char dmlist ;
        int i, starti, endi;
        float dm, jumpdm, constant, ortsamp, tsamp, band, freq, nchans,lastdm;

        printf("Enter sampling time in (ms): ");
        scanf("%f", &ortsamp);

        printf("Enter central observing frequency in (MHz) (PMPS 1372.5 MHz, HTRU 1352 MHz, EFF 1360 MHz) : ");
        scanf("%f", &freq);

        printf("Enter bandwidth in (MHz) (PMPS 288.0 MHz, HTRU 340 MHz, EFF 300 MHz): ");
        scanf("%f", &band);

        printf("Enter number of frequency channels (PMPS 96, HTRU 1024, EFF 512): ");
        scanf("%f", &nchans);

        dm=0.0;
        tsamp=0.0;
        constant=1.205E-7;
	lastdm = 0.0;

        outfile = fopen("dmlist", "w");

        for (i=1; i<15000; i++){

	  tsamp=ortsamp;
	  
	  if (i>=8*nchans){
	    if(i==8*nchans){
	      jumpdm = constant*(i-1)*2*16*ortsamp*((pow(freq,3))/band);  
	      lastdm = dm;
	    }
	    tsamp = 16*ortsamp;
          } else {
	    
	    if (i>=4*nchans){
	      if(i==4*nchans){
		jumpdm = constant*(i-1)*2*8*ortsamp*((pow(freq,3))/band);
		lastdm = dm;
	      }
	    tsamp = 8*ortsamp;
	    } else { 
	      
	      if (i>=2*nchans){
		if(i==2*nchans){
		  jumpdm = constant*(i-1)*2*4*ortsamp*((pow(freq,3))/band);
		  lastdm = dm;
		}
		tsamp = 4*ortsamp;
		
	      } else { 
		
		if (i>=1*nchans){
		  if(i==1*nchans){
		    jumpdm = constant*(i-1)*2*2*ortsamp*((pow(freq,3))/band);
		    lastdm = dm;
		  }
		  tsamp = 2*ortsamp;
		  
		}
	      } 
	    }
	  }          
	  dm = constant*(i-1)*2*tsamp*((pow(freq,3))/band)-jumpdm+lastdm;
          fprintf(outfile,"%f %f\n", tsamp, dm);
          
        }

        fclose(outfile);

        return 0;

}

